%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "semantico.h"
#include "y.tab.h" /* Inclui a definicao dos tokens gerados pelo Yacc */

#define MAX_INDENT 100
int indent_stack[MAX_INDENT] = {0};
int indent_top = 0;
int pending_dedents = 0;
int handle_indent(int current_indent);

/* Historico dos dois ultimos tokens entregues ao parser (usado para detectar create(X)) */
static int h1 = 0, h2 = 0, h1_create = 0, h2_create = 0;

/* O que vem logo depois do identificador atual (ignorando espacos/tabs) */
enum { VEM_NADA = 0, VEM_ID, VEM_COLCHETES, VEM_FECHA_PAREN };
static int espiar_seguinte(void);

#define YY_DECL int _yylex(void)

/* 1. MACRO PODEROSA: Inicia o Lexer forçando-o a checar a indentação na linha 1 */
#define YY_USER_INIT { BEGIN(INDENT_STATE); }
%}

%option yylineno
%option noyywrap

/* 2. Cria o estado exclusivo para processar indentação */
%x INDENT_STATE

DIGIT    [0-9]
ID       [a-zA-Z_][a-zA-Z0-9_]*
STRING   \"([^\\\"]|\\.)*\"
REAL_PAT {DIGIT}+"."{DIGIT}+

%%

 /* ================= ESTADO DE INDENTAÇÃO ================= */

 /* Ignora linhas vazias ou linhas só com comentário e continua esperando código */
<INDENT_STATE>[ \t]*(#[^\r\n]*)?\r?\n   { }

 /* Captura os espaços no início da linha (mesmo que seja 0 espaços) */
<INDENT_STATE>[ \t]+ {
    int current_indent = 0;
    for (int i = 0; i < yyleng; i++) {
        if (yytext[i] == ' ') current_indent++;
        else if (yytext[i] == '\t') current_indent += 4;
    }
    BEGIN(INITIAL);
    { int tok = handle_indent(current_indent); if (tok) return tok; }
}

 /* Linha comecando direto em codigo (indentacao 0): o flex nao casa o padrao
    vazio, entao tratamos aqui devolvendo o caractere para a entrada */
<INDENT_STATE>. {
    yyless(0);
    BEGIN(INITIAL);
    { int tok = handle_indent(0); if (tok) return tok; }
}

 /* ================= ESTADO NORMAL (INITIAL) ================= */

 /* Quando encontra uma quebra de linha normal, volta para o estado de indentação */
\n|\r\n    { 
    BEGIN(INDENT_STATE);
    return NEWLINE; 
}

 /* Ignora espaços e tabs no meio do código */
[ \t]+     ;

 /* Ignora comentários de fim de linha */
#[^\r\n]*  ;

 /* Palavras-chave */
"main"      { return MAIN; }
"endmain"   { return ENDMAIN; }
"sub"       { return SUB; }
"endsub"    { return ENDSUB; }
"while"     { return WHILE; }
"endwhile"  { return ENDWHILE; }
"break"     { return BREAK; }
"if"        { return IF; }
"else"      { return ELSE; }
"endif"     { return ENDIF; }
"return"    { return RETURN; }
"print"     { return PRINT; }
"read"      { return READ; }
"ref"       { return REF; }
"struct"    { return STRUCT; }
"endstruct" { return ENDSTRUCT; }
"true"      { return TRUE; }
"false"     { return FALSE; }
"null"      { return NULL_VAL; }

 /* Tipos de Dados */
"int"      { return INT; }
"real"     { return REAL; }
"string"   { return STRING; }
"bool"     { return BOOL; }

 /* Símbolos e Operadores */
"("        { return LPAREN; }
")"        { return RPAREN; }
"["        { return LBRACKET; }
"]"        { return RBRACKET; }
","        { return COMMA; }
"+"        { return PLUS; }
"-"        { return MINUS; }
"**"       { return POW; }
"*"        { return MUL; }
"/"        { return DIV; }
"<="       { return LEQ; }
">="       { return GEQ; }
"=="       { return EQ; }
"!="       { return NEQ; }
"<"        { return LT; }
">"        { return GT; }
"&&"       { return AND; }
"||"       { return OR; }
"!"        { return NOT; }
"="        { return ASSIGN; }
"."        { return DOT; }

 /* Retornando valores */
{REAL_PAT} { 
    yylval.fval = atof(yytext); 
    return REAL_NUM; 
}
{DIGIT}+   { 
    yylval.ival = atoi(yytext); 
    return INT_NUM; 
}
{STRING}   { 
    yylval.sval = strdup(yytext); 
    return STRING_LITERAL; 
}
{ID}       {
    yylval.sval = strdup(yytext);
    if (buscar_struct(yylval.sval)) return STRUCT_ID;   /* nome de struct ja declarada = tipo */
    /* Identificador desconhecido usado como tipo:
         Pessoa p        -> ID seguido de ID
         Pessoa[] lista  -> ID seguido de []
         create(Pessoa)  -> argumento de create
       O parser reporta "Struct 'X' nao foi declarada". */
    {
        int seguinte = espiar_seguinte();
        int em_create = (h1 == LPAREN && h2 == ID && h2_create);
        if (seguinte == VEM_ID || seguinte == VEM_COLCHETES) return TIPO_INEXISTENTE;
        if (em_create && seguinte == VEM_FECHA_PAREN)      return TIPO_INEXISTENTE;
    }   
    return ID;
}

 /* Caractere Invalido */
.          { fprintf(stderr, "[Erro Lexico] Linha %d: caractere invalido '%s'\n", yylineno, yytext); }

 /* ================= FIM DE ARQUIVO ================= */
<<EOF>>    { 
    if (indent_top > 0) {
        indent_top--;
        return DEDENT; 
    }
    yyterminate(); 
}

%%

/* Wrapper para distribuir múltiplos DEDENTs acumulados */
int yylex(void) {
    int tok;    
    if (pending_dedents > 0) {
        pending_dedents--;
        tok = DEDENT;
    } else {
        tok = _yylex();
    }
    h2 = h1; h2_create = h1_create;
    h1 = tok;
    h1_create = (tok == ID && yylval.sval && strcmp(yylval.sval, "create") == 0);
    return tok;
}

/* Le (sem consumir) os caracteres seguintes na mesma linha e devolve o que encontrou. */
static int espiar_seguinte(void) {
    char buf[64];
    int n = 0, c, res = VEM_NADA, apos_colchete = 0;

    while (n < (int)sizeof(buf)) {
        c = input();
        if (c <= 0) break;                 /* fim de arquivo */
        buf[n++] = (char)c;
        if (c == ' ' || c == '\t') continue;
        if (!apos_colchete) {
            if (isalpha((unsigned char)c) || c == '_') res = VEM_ID;
            else if (c == ')')                         res = VEM_FECHA_PAREN;
            else if (c == '[') { apos_colchete = 1; continue; }
        } else if (c == ']') {
            res = VEM_COLCHETES;
        }
        break;
    }
    while (n > 0) unput(buf[--n]);         /* devolve tudo ao fluxo de entrada */
    return res;
}

/* Compara a indentacao da linha com a pilha. Retorna INDENT, DEDENT ou 0 */
int handle_indent(int current_indent) {
    if (current_indent > indent_stack[indent_top]) {
        indent_stack[++indent_top] = current_indent;
        return INDENT;
    }
    if (current_indent < indent_stack[indent_top]) {
        while (indent_top > 0 && current_indent < indent_stack[indent_top]) {
            indent_top--;
            pending_dedents++;
        }
        if (pending_dedents > 0) {
            pending_dedents--;
            return DEDENT;
        }
    }
    return 0;
}
