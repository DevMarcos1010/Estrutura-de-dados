#include <stdio.h>
#include <stdlib.h>
#include "Fila.h"

struct fila {
    int tam_max;
    int *lista;
    int inicio_fi;
    int fim_fi;
};

Fila* cria_fila(int tam_max) {
    if(tam_max <= 0) return NULL;
    
    Fila *fi;
    fi = (Fila*) malloc(sizeof(struct fila));

    fi->tam_max = tam_max;
    fi->inicio_fi = 0;
    fi->fim_fi = 0;

    fi->lista = (int*) malloc(sizeof(int)*tam_max);

    return fi;
}

void libera_fila(Fila *fi) {
    if(fi == NULL) return;

    free(fi->lista);
    free(fi);
}

int insere_elem_fi(Fila *fi, int elem_fi) {
    if(fi == NULL) return 0; // fila não existe
    if(fi->fim_fi == fi->tam_max) return 0; //fila esta cheia

    fi->lista[fi->fim_fi++] = elem_fi;
    return 1; 
}

int remove_elem_fi(Fila *fi) {
    if(fi == NULL) return 0; // fila não existe 
    if(fi->inicio_fi == fi->fim_fi) return 0; // fila vazia
    
    return fi->lista[fi->inicio_fi++];
}

int fila_vazia(Fila *fi) {
    if(fi->inicio_fi == fi->fim_fi) return 1;
    return 0;
}