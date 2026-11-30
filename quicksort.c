#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

int particionar(int* array, int _len_array, int inicio, int fim) {
    int pivo = array[fim];
    int i = inicio - 1;
    int j = inicio;
    L0:
    if( !(j < fim) ) goto L1;
    {
        if( !(array[j] <= pivo) ) goto L2;
        {
            i = i + 1;
            {
                int _tpc_t = array[i];
                array[i] = array[j];
                array[j] = _tpc_t;
            }
        }
        L2: ;
        j = j + 1;
    }
    goto L0;
    L1: ;
    {
        int _tpc_t = array[i + 1];
        array[i + 1] = array[fim];
        array[fim] = _tpc_t;
    }
    return i + 1;
}

void quicksort(int* array, int _len_array, int inicio, int fim) {
    if( !(inicio < fim) ) goto L4;
    {
        int indice_pivo = particionar(array, _len_array, inicio, fim);
        quicksort(array, _len_array, inicio, indice_pivo - 1);
        quicksort(array, _len_array, indice_pivo + 1, fim);
    }
    L4: ;
}

int main(void) {
    int _tmp_array[] = {10, 7, 8, 9, 1, 5};
    int _len_array = sizeof(_tmp_array) / sizeof(int);
    int* array = malloc(sizeof(_tmp_array));
    memcpy(array, _tmp_array, sizeof(_tmp_array));
    int tamanho = _len_array;
    int k = 0;
    printf("%s\n", "Array original:");
    L6:
    if( !(k < tamanho) ) goto L7;
    {
        printf("%d\n", array[k]);
        k = k + 1;
    }
    goto L6;
    L7: ;
    quicksort(array, _len_array, 0, tamanho - 1);
    printf("%s\n", "Array ordenado: ");
    k = 0;
    L8:
    if( !(k < tamanho) ) goto L9;
    {
        printf("%d\n", array[k]);
        k = k + 1;
    }
    goto L8;
    L9: ;
    return 0;
}

