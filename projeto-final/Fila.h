#ifndef FILA_H
#define FILA_H

typedef struct fila Fila;

// criacao

Fila* cria_fila(int tam_max);
void libera_fila(Fila *fi);

// insercao e remocao

int insere_elem_fi(Fila *fi, int elem_fi);
int remove_elem_fi(Fila *fi);

// consulta

int fila_vazia(Fila *fi);

#endif