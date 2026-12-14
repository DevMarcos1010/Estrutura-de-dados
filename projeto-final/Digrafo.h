#ifndef DIGRAFO_H
#define DIGRAFO_H

#include "Fila.h"

typedef struct digrafo Digrafo;

/* --- criacao e destruicao ---------------------------------- */

Digrafo* cria_Digrafo(int num_vert, int grau_max);

Digrafo* gerador_Digrafo(int num_vert, int **lista_adj);

void libera_Digrafo(Digrafo* gr);

/* --- operacoes sobre arestas --------------------------------
   Devolvem 1 em caso de sucesso e 0 caso contrario. ---------- */

int insereAresta(Digrafo* gr, int orig, int dest);

int removeAresta(Digrafo* gr, int orig, int dest);

/* --- consulta ----------------------------------------------- */

void imprime_Digrafo(Digrafo* gr);

/* --- Algoritmo de Kahn -------------------------------------- */

int ordena_Digrafo(Digrafo* gr, int *lista_ord);

#endif 
