#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "semantico.h"

#define MAX_ERROS 100 
#define MAX_TAM_MSG 256

static Simbolo *tabela_simbolos = NULL;
static StructDef *tabela_structs = NULL;
static int escopo_atual = 0;
static int erros_semanticos_totais = 0;

// Estrutura para armazenar cada erro 
typedef struct { 
    int linha; 
    char mensagem[MAX_TAM_MSG]; 
} ErroSemantico;

static ErroSemantico lista_erros[MAX_ERROS];

void iniciar_semantico(void) {
    tabela_simbolos = NULL;
    tabela_structs = NULL;
    escopo_atual = 0;
    erros_semanticos_totais = 0;
}

int obter_qtd_erros_semanticos(void) {
    return erros_semanticos_totais;
}

void erro_semantico(int linha, const char *fmt, ...) {
    if (erros_semanticos_totais < MAX_ERROS){
        lista_erros[erros_semanticos_totais].linha = linha;
        va_list args; 
        va_start(args, fmt); 
        vsnprintf(lista_erros[erros_semanticos_totais].mensagem, MAX_TAM_MSG, fmt, args); 
        va_end(args); 
        erros_semanticos_totais++;
    }
}

// Imprime todos os erros acumulados ao final 
void imprimir_erros_semanticos(void) { 
    if (erros_semanticos_totais > 0) { 
        for (int i = 0; i < erros_semanticos_totais; i++) { 
            fprintf(stderr, "[Erro Semantico] Linha %d: %s\n", lista_erros[i].linha, lista_erros[i].mensagem); 
        } 
    } 
}
 
void entrar_escopo(void) {
    escopo_atual++;
}

void sair_escopo(void) {
    /* Remove todos os símbolos declarados no escopo que está fechando */
    while (tabela_simbolos != NULL && tabela_simbolos->nivel_escopo == escopo_atual) {
        Simbolo *temp = tabela_simbolos;
        tabela_simbolos = tabela_simbolos->prox;
        free(temp->nome);
        if (temp->params) free(temp->params);
        if (temp->params_ref) free(temp->params_ref);
        free(temp);
    }
    escopo_atual--;
}

Simbolo* buscar_no_escopo_atual(const char *nome) {
    for (Simbolo *s = tabela_simbolos; s != NULL; s = s->prox) {
        if (s->nivel_escopo < escopo_atual) break;
        if (strcmp(s->nome, nome) == 0) return s;
    }
    return NULL;
}

Simbolo* buscar_simbolo(const char *nome) {
    for (Simbolo *s = tabela_simbolos; s != NULL; s = s->prox) {
        if (strcmp(s->nome, nome) == 0) return s;
    }
    return NULL;
}

Simbolo* inserir_variavel_ref(const char *nome, Tipo tipo, int is_ref, int linha) {
    if (buscar_no_escopo_atual(nome) != NULL) {
        erro_semantico(linha, "Identificador '%s' ja declarado neste escopo.", nome);
        return NULL;
    }
    Simbolo *s = calloc(1, sizeof(Simbolo));
    s->nome = strdup(nome);
    s->tipo = tipo;
    s->is_func = 0;
    s->is_ref = is_ref;
    s->num_params = 0;
    s->params = NULL;
    s->params_ref = NULL;
    s->nivel_escopo = escopo_atual;
    s->prox = tabela_simbolos;
    tabela_simbolos = s;
    return s;
}

Simbolo* inserir_variavel(const char *nome, Tipo tipo, int linha) {
        
    return inserir_variavel_ref(nome, tipo, 0, linha);
}

Simbolo* inserir_funcao_ref(const char *nome, Tipo retorno, int num_params, Tipo *params, int *params_ref, int linha) {
    if (buscar_no_escopo_atual(nome) != NULL) {
        erro_semantico(linha, "Subrotina '%s' ja declarada.", nome);
        return NULL;
    }
    Simbolo *s = calloc(1, sizeof(Simbolo));
    s->nome = strdup(nome);
    s->tipo = retorno;
    s->is_func = 1;
    s->is_ref = 0;
    s->num_params = num_params;
    s->params = NULL;
    s->params_ref = NULL;

    if (num_params > 0) {
        s->params = (Tipo*) malloc(sizeof(Tipo) * num_params);
        memcpy(s->params, params, sizeof(Tipo) * num_params);
        s->params_ref = (int*) calloc(num_params, sizeof(int));
        if (params_ref != NULL) {
            memcpy(s->params_ref, params_ref, sizeof(int) * num_params);
        }
    }

    s->nivel_escopo = escopo_atual;
    s->prox = tabela_simbolos;
    tabela_simbolos = s;
    return s;
}

Simbolo* inserir_funcao(const char *nome, Tipo retorno, int num_params, Tipo *params, int linha) {
    return inserir_funcao_ref(nome, retorno, num_params, params, NULL, linha);
}

/* ---------- Gerenciamento de Structs ---------- */

StructDef* buscar_struct(const char *nome) {
    for (StructDef *st = tabela_structs; st != NULL; st = st->prox) {
        if (strcmp(st->nome, nome) == 0) return st;
    }
    return NULL;
}

StructDef* inserir_struct(const char *nome, int linha) {
    if (buscar_struct(nome) != NULL || buscar_simbolo(nome) != NULL) {
        erro_semantico(linha, "Struct '%s' ja declarada.", nome);
        return NULL;
    }
    StructDef *st = calloc(1, sizeof(StructDef));
    strncpy(st->nome, nome, 63);
    st->nome[63] = '\0';
    st->prox = tabela_structs;
    tabela_structs = st;
    return st;
}

int adicionar_campo_struct(StructDef *st, const char *nome_campo, Tipo tipo_campo, int is_ref, int linha) {
    if (!st) return 0;

    if (!is_ref && tipo_campo.base == TIPO_STRUCT && tipo_campo.dimensao == 0) {
        if (buscar_struct(tipo_campo.nome_struct) != NULL) {
            erro_semantico(linha, "Campo '%s' do tipo struct '%s' deve ser declarado por referencia ('ref %s %s').",
                           nome_campo, tipo_campo.nome_struct, tipo_campo.nome_struct, nome_campo);
        }
        return 0;
    }

    for (int i = 0; i < st->num_campos; i++) {
        if (strcmp(st->campos[i].nome, nome_campo) == 0) {
            erro_semantico(linha, "Campo '%s' duplicado na struct '%s'.", nome_campo, st->nome);
            return 0;
        }
    }
    if (st->num_campos >= 32) {
        erro_semantico(linha, "Limite maximo de 32 campos excedido na struct '%s'.", st->nome);
        return 0;
    }
    strncpy(st->campos[st->num_campos].nome, nome_campo, 63);
    st->campos[st->num_campos].nome[63] = '\0';
    st->campos[st->num_campos].tipo = tipo_campo;
    st->campos[st->num_campos].is_ref = is_ref;
    st->num_campos++;
    return 1;
}

CampoStruct* buscar_campo_struct_info(const char *nome_struct, const char *nome_campo) {
    StructDef *st = buscar_struct(nome_struct);
    if (!st) return NULL;
    for (int i = 0; i < st->num_campos; i++) {
        if (strcmp(st->campos[i].nome, nome_campo) == 0) {
            return &st->campos[i];
        }
    }
    return NULL;
}

Tipo buscar_campo_struct(const char *nome_struct, const char *nome_campo) {
    CampoStruct *cf = buscar_campo_struct_info(nome_struct, nome_campo);
    if (!cf) return criar_tipo(TIPO_ERRO, 0);
    return cf->tipo;
}

/* ---------- Utilitarios de Tipo e Verificacoes ---------- */

Tipo criar_tipo(TipoBase base, int dimensao) {
    Tipo t;
    t.base = base;
    t.dimensao = dimensao;
    t.nome_struct[0] = '\0';
    return t;
}

Tipo criar_tipo_struct(const char *nome_struct, int dimensao) {
    Tipo t;
    t.base = TIPO_STRUCT;
    t.dimensao = dimensao;
    strncpy(t.nome_struct, nome_struct, 63);
    t.nome_struct[63] = '\0';
    return t;
}

Tipo parse_tipo_string(const char *str) {
    if (!str || str[0] == '\0') return criar_tipo(TIPO_VOID, 0);

    int dim = 0;
    for (const char *p = str; *p; p++) {
        if (*p == '[') dim++;
    }

    char base_nome[64];
    size_t len = strcspn(str, "[");
    if (len >= sizeof(base_nome)) len = sizeof(base_nome) - 1;
    strncpy(base_nome, str, len);
    base_nome[len] = '\0';

    if (strcmp(base_nome, "int") == 0)    return criar_tipo(TIPO_INT, dim);
    if (strcmp(base_nome, "real") == 0)   return criar_tipo(TIPO_REAL, dim);
    if (strcmp(base_nome, "string") == 0) return criar_tipo(TIPO_STRING, dim);
    if (strcmp(base_nome, "bool") == 0)   return criar_tipo(TIPO_BOOL, dim);
    /* Struct inexistente: o erro "nao foi declarada" ja foi emitido pelo parser;
       devolve TIPO_ERRO para nao gerar erros em cascata. */
    if (buscar_struct(base_nome) == NULL) return criar_tipo(TIPO_ERRO, dim);
    
    return criar_tipo_struct(base_nome, dim);
}

const char* tipo_para_string(Tipo t) {
    static char bufs[4][64];
    static int idx = 0;
    char *buf = bufs[idx];
    idx = (idx + 1) % 4;

    const char *base_str = "erro";
    switch (t.base) {
        case TIPO_VOID:   base_str = "void"; break;
        case TIPO_INT:    base_str = "int"; break;
        case TIPO_REAL:   base_str = "real"; break;
        case TIPO_STRING: base_str = "string"; break;
        case TIPO_BOOL:   base_str = "bool"; break;
        case TIPO_STRUCT: base_str = t.nome_struct; break;
        case TIPO_NULL:   base_str = "null"; break;
        default: break;
    }
    strcpy(buf, base_str);
    for (int i = 0; i < t.dimensao && i < 10; i++) {
        strcat(buf, "[]");
    }
    return buf;
}

int tipos_compativeis(Tipo destino, Tipo origem) {
    if (destino.base == TIPO_ERRO || origem.base == TIPO_ERRO) return 1; /* Evita cascata de erros */
    if (destino.dimensao != origem.dimensao) return 0;

    if (destino.base == TIPO_STRUCT || origem.base == TIPO_STRUCT) {
        return destino.base == TIPO_STRUCT && origem.base == TIPO_STRUCT &&
               strcmp(destino.nome_struct, origem.nome_struct) == 0;
    }

    if (destino.base == origem.base) return 1;
    /* Coerção implícita permitida: int -> real (apenas para escalares) */
    if (destino.dimensao == 0 && destino.base == TIPO_REAL && origem.base == TIPO_INT) return 1;
    return 0;
}

int tipos_identicos(Tipo t1, Tipo t2) {
    if (t1.base == TIPO_ERRO || t2.base == TIPO_ERRO) return 1;
    if (t1.base != t2.base || t1.dimensao != t2.dimensao) return 0;
    if (t1.base == TIPO_STRUCT) {
        return strcmp(t1.nome_struct, t2.nome_struct) == 0;
    }
    return 1;
}

Tipo verificar_binario_aritmetico(Tipo t1, Tipo t2, const char *op, int linha) {
    if (t1.base == TIPO_ERRO || t2.base == TIPO_ERRO) return criar_tipo(TIPO_ERRO, 0);

    if (t1.dimensao > 0 || t2.dimensao > 0) {
        erro_semantico(linha, "Operador '%s' nao pode ser aplicado diretamente a arrays.", op);
        return criar_tipo(TIPO_ERRO, 0);
    }

    /* Concatenação de strings com '+' */
    if (strcmp(op, "+") == 0 && t1.base == TIPO_STRING && t2.base == TIPO_STRING) {
        return criar_tipo(TIPO_STRING, 0);
    }

    if ((t1.base == TIPO_INT || t1.base == TIPO_REAL) &&
        (t2.base == TIPO_INT || t2.base == TIPO_REAL)) {
        if (t1.base == TIPO_REAL || t2.base == TIPO_REAL) {
            return criar_tipo(TIPO_REAL, 0);
        }
        return criar_tipo(TIPO_INT, 0);
    }

    erro_semantico(linha, "Tipos incompativeis '%s' e '%s' para o operador '%s'.",
                   tipo_para_string(t1), tipo_para_string(t2), op);
    return criar_tipo(TIPO_ERRO, 0);
}

Tipo verificar_unario_aritmetico(Tipo t, const char *op, int linha) {
    if (t.base == TIPO_ERRO) return criar_tipo(TIPO_ERRO, 0);

    if (t.dimensao > 0) {
        erro_semantico(linha, "Operador unario '%s' nao pode ser aplicado a arrays.", op);
        return criar_tipo(TIPO_ERRO, 0);
    }

    if (t.base == TIPO_INT || t.base == TIPO_REAL) {
        return t;
    }

    erro_semantico(linha, "Operador unario '%s' exige operando numerico ('int' ou 'real'), recebeu '%s'.",
                   op, tipo_para_string(t));
    return criar_tipo(TIPO_ERRO, 0);
}

Tipo verificar_relacional(Tipo t1, Tipo t2, const char *op, int linha) {
    if (t1.base == TIPO_ERRO || t2.base == TIPO_ERRO) return criar_tipo(TIPO_ERRO, 0);

    if (t1.dimensao > 0 || t2.dimensao > 0) {
        erro_semantico(linha, "Comparacao '%s' invalida entre arrays.", op);
        return criar_tipo(TIPO_ERRO, 0);
    }

    if ((t1.base == TIPO_INT || t1.base == TIPO_REAL) &&
        (t2.base == TIPO_INT || t2.base == TIPO_REAL)) {
        return criar_tipo(TIPO_BOOL, 0);
    }

    if (t1.base == TIPO_STRING && t2.base == TIPO_STRING &&
       (strcmp(op, "==") == 0 || strcmp(op, "!=") == 0)) {
        return criar_tipo(TIPO_BOOL, 0);
    }

    if (t1.base == TIPO_BOOL && t2.base == TIPO_BOOL &&
       (strcmp(op, "==") == 0 || strcmp(op, "!=") == 0)) {
        return criar_tipo(TIPO_BOOL, 0);
    }

    erro_semantico(linha, "Nao e possivel comparar '%s' com '%s' usando '%s'.",
                   tipo_para_string(t1), tipo_para_string(t2), op);
    return criar_tipo(TIPO_ERRO, 0);
}

Tipo verificar_binario_logico(Tipo t1, Tipo t2, const char *op, int linha) {
    if (t1.base == TIPO_ERRO || t2.base == TIPO_ERRO) return criar_tipo(TIPO_ERRO, 0);

    if (t1.base != TIPO_BOOL || t1.dimensao != 0 ||
        t2.base != TIPO_BOOL || t2.dimensao != 0) {
        erro_semantico(linha, "Operador '%s' exige operandos do tipo 'bool', recebeu '%s' e '%s'.",
                       op, tipo_para_string(t1), tipo_para_string(t2));
        return criar_tipo(TIPO_ERRO, 0);
    }

    return criar_tipo(TIPO_BOOL, 0);
}

Tipo verificar_unario_logico(Tipo t, const char *op, int linha) {
    if (t.base == TIPO_ERRO) return criar_tipo(TIPO_ERRO, 0);

    if (t.base != TIPO_BOOL || t.dimensao != 0) {
        erro_semantico(linha, "Operador '%s' exige operando do tipo 'bool', recebeu '%s'.",
                       op, tipo_para_string(t));
        return criar_tipo(TIPO_ERRO, 0);
    }

    return criar_tipo(TIPO_BOOL, 0);
}
