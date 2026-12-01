#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

void inserir(int* *chaves, int *_len_chaves, int* *esquerda, int *_len_esquerda, int* *direita, int *_len_direita, int valor) {
    int atual = 0;
    bool inserido = false;
    L0:
    if( !(inserido == false) ) goto L1;
    {
        if( !(valor < (*chaves)[atual]) ) goto L2;
        {
            if( !((*esquerda)[atual] == -(1)) ) goto L4;
            {
                (*chaves) = realloc((*chaves), ((*_len_chaves) + 1) * sizeof(*(*chaves)));
                (*chaves)[(*_len_chaves)] = valor;
                (*_len_chaves) = (*_len_chaves) + 1;
                (*esquerda) = realloc((*esquerda), ((*_len_esquerda) + 1) * sizeof(*(*esquerda)));
                (*esquerda)[(*_len_esquerda)] = -(1);
                (*_len_esquerda) = (*_len_esquerda) + 1;
                (*direita) = realloc((*direita), ((*_len_direita) + 1) * sizeof(*(*direita)));
                (*direita)[(*_len_direita)] = -(1);
                (*_len_direita) = (*_len_direita) + 1;
                (*esquerda)[atual] = (*_len_chaves) - 1;
                inserido = true;
            }
            goto L5;
            L4: ;
            {
                atual = (*esquerda)[atual];
            }
            L5: ;
        }
        goto L3;
        L2: ;
        {
            if( !(valor > (*chaves)[atual]) ) goto L6;
            {
                if( !((*direita)[atual] == -(1)) ) goto L8;
                {
                    (*chaves) = realloc((*chaves), ((*_len_chaves) + 1) * sizeof(*(*chaves)));
                    (*chaves)[(*_len_chaves)] = valor;
                    (*_len_chaves) = (*_len_chaves) + 1;
                    (*esquerda) = realloc((*esquerda), ((*_len_esquerda) + 1) * sizeof(*(*esquerda)));
                    (*esquerda)[(*_len_esquerda)] = -(1);
                    (*_len_esquerda) = (*_len_esquerda) + 1;
                    (*direita) = realloc((*direita), ((*_len_direita) + 1) * sizeof(*(*direita)));
                    (*direita)[(*_len_direita)] = -(1);
                    (*_len_direita) = (*_len_direita) + 1;
                    (*direita)[atual] = (*_len_chaves) - 1;
                    inserido = true;
                }
                goto L9;
                L8: ;
                {
                    atual = (*direita)[atual];
                }
                L9: ;
            }
            goto L7;
            L6: ;
            {
                inserido = true;
            }
            L7: ;
        }
        L3: ;
    }
    goto L0;
    L1: ;
}

void imprimir(int* *chaves, int *_len_chaves, int* *esquerda, int *_len_esquerda, int* *direita, int *_len_direita, int atual, int nivel) {
    if( !(atual != -(1)) ) goto L10;
    {
        printf("%s %d %s %d\n", "Nivel:", nivel, "Chave:", (*chaves)[atual]);
        imprimir(&((*chaves)), &((*_len_chaves)), &((*esquerda)), &((*_len_esquerda)), &((*direita)), &((*_len_direita)), (*esquerda)[atual], nivel + 1);
        imprimir(&((*chaves)), &((*_len_chaves)), &((*esquerda)), &((*_len_esquerda)), &((*direita)), &((*_len_direita)), (*direita)[atual], nivel + 1);
    }
    L10: ;
}

int main(void) {
    int _tmp_valores[] = {50, 30, 70, 20, 40, 60, 80};
    int _len_valores = sizeof(_tmp_valores) / sizeof(int);
    int* valores = malloc(sizeof(_tmp_valores));
    memcpy(valores, _tmp_valores, sizeof(_tmp_valores));
    int _tmp_chaves[] = {valores[0]};
    int _len_chaves = sizeof(_tmp_chaves) / sizeof(int);
    int* chaves = malloc(sizeof(_tmp_chaves));
    memcpy(chaves, _tmp_chaves, sizeof(_tmp_chaves));
    int _tmp_esquerda[] = {-(1)};
    int _len_esquerda = sizeof(_tmp_esquerda) / sizeof(int);
    int* esquerda = malloc(sizeof(_tmp_esquerda));
    memcpy(esquerda, _tmp_esquerda, sizeof(_tmp_esquerda));
    int _tmp_direita[] = {-(1)};
    int _len_direita = sizeof(_tmp_direita) / sizeof(int);
    int* direita = malloc(sizeof(_tmp_direita));
    memcpy(direita, _tmp_direita, sizeof(_tmp_direita));
    int raiz = 0;
    int i = 1;
    L12:
    if( !(i < _len_valores) ) goto L13;
    {
        inserir(&(chaves), &(_len_chaves), &(esquerda), &(_len_esquerda), &(direita), &(_len_direita), valores[i]);
        i = i + 1;
    }
    goto L12;
    L13: ;
    i = 0;
    L14:
    if( !(i < _len_chaves) ) goto L15;
    {
        printf("%d %d %d\n", chaves[i], esquerda[i], direita[i]);
        i = i + 1;
    }
    goto L14;
    L15: ;
    int atual_minimo = raiz;
    int nivel_minimo = 0;
    L16:
    if( !(esquerda[atual_minimo] != -(1)) ) goto L17;
    {
        atual_minimo = esquerda[atual_minimo];
        nivel_minimo = nivel_minimo + 1;
    }
    goto L16;
    L17: ;
    printf("%s %d %s %d\n", "Menor valor:", chaves[atual_minimo], "Nivel:", nivel_minimo);
    int atual_maximo = raiz;
    int nivel_maximo = 0;
    L18:
    if( !(direita[atual_maximo] != -(1)) ) goto L19;
    {
        atual_maximo = direita[atual_maximo];
        nivel_maximo = nivel_maximo + 1;
    }
    goto L18;
    L19: ;
    printf("%s %d %s %d\n", "Maior valor:", chaves[atual_maximo], "Nivel:", nivel_maximo);
    printf("%s\n", "Arvore binaria:");
    imprimir(&(chaves), &(_len_chaves), &(esquerda), &(_len_esquerda), &(direita), &(_len_direita), raiz, 0);
    return 0;
}

