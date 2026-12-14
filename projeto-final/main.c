#include <stdio.h>
#include <stdlib.h>
#include "Digrafo.h"

void imprime_ordenacao(int tem_ciclo, int *lista_ord, int num_vert) {
    puts("\n------------------------------------------------------------");
    puts("Algoritmo de Kahn - Ordenação Topológica");
    printf("------------------------------------------------------------\n  ");
    for(int i = 0; i < num_vert; i++){
        if(lista_ord[i] == -1) break;
        printf("%d -> ", lista_ord[i]);
    }
    puts("fim");
    
    printf("\nVeredito: ");
    // verifica se foi possível ordenar todo o grafo
    if(!tem_ciclo) { 
        puts("Foi possível ordenar o grafo. É um DAG (grafo direcional acíclico)\n");
    } else {
        puts("Não foi possível ordenar o grafo. Não é um DAG\n");
    }       
    return;
}

int main(void) {

    int num_vert = 8; // num_vert nunca pode ser maior que len(lista_adj)
    int *lista_adj[] = {
        (int[]) {1,2,3,-1},
        (int[]) {4,-1},
        (int[]) {5,-1},
        (int[]) {6,-1},
        (int[]) {3,7,-1},
        (int[]) {6,-1},
        (int[]) {7,-1},
        (int[]) {-1}
    };
    //printf("halo ");  

    Digrafo *gr = gerador_Digrafo(num_vert, lista_adj);
    imprime_Digrafo(gr);
    int lista_ord[num_vert];
    int tem_ciclo = ordena_Digrafo(gr, lista_ord);
    imprime_ordenacao(tem_ciclo, lista_ord, num_vert);

    libera_Digrafo(gr);
    return 0;
}