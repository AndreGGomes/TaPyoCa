#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

struct node {
    int valor;
    struct node *next;
};

void imprimir_lista(struct node *inicio) {
    struct node *atual = inicio;
    L0:
    if( !(atual != NULL) ) goto L1;
    {
        printf("%d\n", (atual)->valor);
        atual = (atual)->next;
    }
    goto L0;
    L1: ;
}

int main(void) {
    struct node *raiz = calloc(1, sizeof(struct node));
    int valor;
    int contador = 0;
    printf("%s\n", "digite o valor do elemento raiz (negativo para sair):");
    if( scanf("%d", &(raiz)->valor) == 1 ) goto L2;
    fprintf(stderr, "Erro em tempo de execucao: esperado 'int'.\n");
    exit(1);
    L2:;
    contador = contador + 1;
    struct node *anterior = raiz;
    L3:
    if( !(true) ) goto L4;
    {
        printf("%s %d\n", "digite o elemento", contador);
        if( scanf("%d", &valor) == 1 ) goto L5;
        fprintf(stderr, "Erro em tempo de execucao: esperado 'int'.\n");
        exit(1);
        L5:;
        if( !(valor < 0) ) goto L6;
        {
            goto L4;
        }
        L6: ;
        struct node *proximo = calloc(1, sizeof(struct node));
        (proximo)->valor = valor;
        (anterior)->next = proximo;
        anterior = proximo;
        contador = contador + 1;
    }
    goto L3;
    L4: ;
    printf("%s\n", "Elementos da lista:");
    imprimir_lista(raiz);
    return 0;
}

