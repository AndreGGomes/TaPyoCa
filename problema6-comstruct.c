#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

struct No {
    int chave;
    struct No *esquerda;
    struct No *direita;
};

struct ItemFila {
    struct No *no;
    int nivel;
    struct ItemFila *prox;
};

void inserir(struct No *raiz, int valor) {
    struct No *atual = raiz;
    bool inserido = false;
    L0:
    if( !(inserido == false) ) goto L1;
    {
        if( !(valor < (atual)->chave) ) goto L2;
        {
            if( !((atual)->esquerda == NULL) ) goto L4;
            {
                struct No *novo = calloc(1, sizeof(struct No));
                (novo)->chave = valor;
                (atual)->esquerda = novo;
                inserido = true;
            }
            goto L5;
            L4: ;
            {
                atual = (atual)->esquerda;
            }
            L5: ;
        }
        goto L3;
        L2: ;
        {
            if( !((atual)->direita == NULL) ) goto L6;
            {
                struct No *novo = calloc(1, sizeof(struct No));
                (novo)->chave = valor;
                (atual)->direita = novo;
                inserido = true;
            }
            goto L7;
            L6: ;
            {
                atual = (atual)->direita;
            }
            L7: ;
        }
        L3: ;
    }
    goto L0;
    L1: ;
}

void imprimir_nivel_a_nivel(struct No *raiz) {
    if( !(raiz != NULL) ) goto L8;
    {
        struct ItemFila *inicio = calloc(1, sizeof(struct ItemFila));
        (inicio)->no = raiz;
        (inicio)->nivel = 0;
        struct ItemFila *fim = inicio;
        L10:
        if( !(inicio != NULL) ) goto L11;
        {
            struct No *atual = (inicio)->no;
            int nivel_atual = (inicio)->nivel;
            printf("%s %d %s %d\n", "Nivel", nivel_atual, ":", (atual)->chave);
            if( !((atual)->esquerda != NULL) ) goto L12;
            {
                struct ItemFila *novo_esq = calloc(1, sizeof(struct ItemFila));
                (novo_esq)->no = (atual)->esquerda;
                (novo_esq)->nivel = nivel_atual + 1;
                (fim)->prox = novo_esq;
                fim = novo_esq;
            }
            L12: ;
            if( !((atual)->direita != NULL) ) goto L14;
            {
                struct ItemFila *novo_dir = calloc(1, sizeof(struct ItemFila));
                (novo_dir)->no = (atual)->direita;
                (novo_dir)->nivel = nivel_atual + 1;
                (fim)->prox = novo_dir;
                fim = novo_dir;
            }
            L14: ;
            inicio = (inicio)->prox;
        }
        goto L10;
        L11: ;
    }
    L8: ;
}

int main(void) {
    int _tmp_valores[] = {50, 30, 70, 20, 40, 60, 80};
    int _len_valores = sizeof(_tmp_valores) / sizeof(int);
    int* valores = malloc(sizeof(_tmp_valores));
    memcpy(valores, _tmp_valores, sizeof(_tmp_valores));
    struct No *raiz = calloc(1, sizeof(struct No));
    (raiz)->chave = valores[0];
    int i = 1;
    L16:
    if( !(i < _len_valores) ) goto L17;
    {
        inserir(raiz, valores[i]);
        i = i + 1;
    }
    goto L16;
    L17: ;
    struct No *atual_minimo = raiz;
    int nivel_minimo = 0;
    L18:
    if( !((atual_minimo)->esquerda != NULL) ) goto L19;
    {
        atual_minimo = (atual_minimo)->esquerda;
        nivel_minimo = nivel_minimo + 1;
    }
    goto L18;
    L19: ;
    printf("%s %d %s %d\n", "Chave minima:", (atual_minimo)->chave, "| Nivel:", nivel_minimo);
    struct No *atual_maximo = raiz;
    int nivel_maximo = 0;
    L20:
    if( !((atual_maximo)->direita != NULL) ) goto L21;
    {
        atual_maximo = (atual_maximo)->direita;
        nivel_maximo = nivel_maximo + 1;
    }
    goto L20;
    L21: ;
    printf("%s %d %s %d\n", "Chave maxima:", (atual_maximo)->chave, "| Nivel:", nivel_maximo);
    printf("%s\n", "Arvore binaria de busca (nivel a nivel):");
    imprimir_nivel_a_nivel(raiz);
    return 0;
}

