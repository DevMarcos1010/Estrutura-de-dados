#include "Digrafo.h"
#include <stdio.h>
#include <stdlib.h>

/*--- DISCLAIMER ---------------------------------------------------------------------------
   Neste projeto foram utilizadas as implementacoes de filas e grafos dadas em aula como
base, e sofreram adaptacoes conforme necessidade do algoritmo de Kahn.
-------------------------------------------------------------------------------------------- */

struct digrafo {
    int num_vert;
    int grau_max;
    int **vizinhos;
    int *in_grau;
    int *out_grau;
    int *visitado;
};

/* ------------------------------------------------------------
    Criacao e destruicao
   ------------------------------------------------------------ */

Digrafo* cria_Digrafo(int num_vert, int grau_max) {
    Digrafo *gr;
    int v;
    if (num_vert <= 0 || grau_max <= 0)
        return NULL;
    gr = (Digrafo*) malloc(sizeof(struct digrafo));
    if (gr == NULL)
        return NULL;
    gr->num_vert = num_vert;
    gr->grau_max = grau_max;
    gr->vizinhos = NULL;
    /* calloc: todos os graus comecam em 0 */
    gr->in_grau = (int*) calloc(num_vert,
 sizeof(int));
    if (gr->in_grau == NULL) {
        free(gr);
        return NULL;
    }
    gr->out_grau = (int*) calloc(num_vert,
 sizeof(int));
    if (gr->out_grau == NULL) {
        free(gr);
        return NULL;
    }
    gr->visitado = (int*) calloc(num_vert, sizeof(int));
    if (gr->visitado == NULL) {
        free(gr);
        return NULL;
    }



    /* calloc no vetor de ponteiros: linhas ainda nao alocadas valem
       NULL, o que permite liberar com seguranca em caso de falha */
    gr->vizinhos = (int**) calloc(num_vert,
 sizeof(int*));
    if (gr->vizinhos == NULL) {
        libera_Digrafo(gr);
        return NULL;
    }
    for (v = 0; v < num_vert; v++) {
        gr->vizinhos[v] = (int*) calloc(grau_max, sizeof(int));
        if (gr->vizinhos[v] == NULL) {
            libera_Digrafo(gr);   /* libera tudo o que ja foi alocado */
            return NULL;
        }
    }
    return gr;
}

Digrafo* gerador_Digrafo(int num_vert, int **lista_adj) {
    if(num_vert < 0 || lista_adj == NULL) return NULL;

    int grau_max = 0;
    int grau_atual = 0;

    for(int i = 0; i < num_vert; i++) {
        while(lista_adj[i][grau_atual] >= 0) {
            grau_atual++;
        }
        if(grau_atual > grau_max) grau_max = grau_atual;
        grau_atual = 0;
    }

    Digrafo *gr;
    gr = cria_Digrafo(num_vert, grau_max);

    for(int i = 0; i < num_vert; i++) {
        for(int j = 0; j < grau_max; j++) {
            if(lista_adj[i][j] < 0) break;
            gr->vizinhos[i][j] = lista_adj[i][j];
            gr->out_grau[i]++;
            gr->in_grau[lista_adj[i][j]]++;
            //printf("\n%d -> %d (%d)", i, gr->vizinhos[i][j], gr->in_grau[lista_adj[i][j]]);
            //insereAresta(gr, i, lista_adj[i][grau_atual]);
        }
    }  
    return gr;  
}

void libera_Digrafo(Digrafo* gr) {
    int v;
    if (gr == NULL)
        return;
    /* primeiro cada linha, enquanto os ponteiros ainda existem */
    if (gr->vizinhos != NULL) {
        for (v = 0; v < gr->num_vert;v++)
            free(gr->vizinhos[v]);       /* free(NULL) nao faz nada */
        free(gr->vizinhos);
    }

    free(gr->out_grau);
    free(gr->in_grau);
    free(gr->visitado);
    free(gr);                           /* por ultimo, a estrutura */
}

/* ------------------------------------------------------------
    Operacoes sobre arestas
   ------------------------------------------------------------ */

int insereAresta(Digrafo* gr, int orig, int dest) {
    if (gr == NULL)
        return 0;
    if (orig < 0 || orig >= gr->num_vert)
        return 0;
    if (dest < 0 || dest >= gr->num_vert)
        return 0;
    if (gr->out_grau[orig] == gr->grau_max)     /* linha cheia */
        return 0;

    /* grava na primeira posicao livre da linha de orig */
    gr->vizinhos[orig][gr->out_grau[orig]] = dest;
    gr->out_grau[orig]++;
    gr->in_grau[dest]++;

    return 1;
}

int removeAresta(Digrafo* gr, int orig, int dest) {
    int i = 0;
    if (gr == NULL)
        return 0;
    if (orig < 0 || orig >= gr->num_vert)
        return 0;
    if (dest < 0 || dest >= gr->num_vert)
        return 0;

    /* busca sequencial de dest na linha de orig */
    while (i < gr->out_grau[orig] && gr->vizinhos[orig][i] != dest)
        i++;
    if (i == gr->out_grau[orig])                /* aresta inexistente */
        return 0;

    /* o ultimo vizinho ocupa a posicao removida: sem deslocamento */
    gr->out_grau[orig]--;
    gr->in_grau[dest]--;
    gr->vizinhos[orig][i] = gr->vizinhos[orig][gr->out_grau[orig]];
    // TODO: dar uma olhada nesse de cima depois 
    return 1;
}

/* ------------------------------------------------------------
    Consulta
   ------------------------------------------------------------ */

void imprime_Digrafo(Digrafo* gr) {
    int v, i;
    if (gr == NULL)
        return;

    puts("\n------------------------------------------------------------");
    puts("Grafo Dirigido");
    puts("------------------------------------------------------------");

    for (v = 0; v < gr->num_vert; v++) {
        printf("  %d (in %d) -> (out %d) ", v, gr->in_grau[v], gr->out_grau[v]);
        for (i = 0; i < gr->out_grau[v]; i++) {
            printf(" %d", gr->vizinhos[v][i]);
        }
        printf("\n");
    }
}

/* ------------------------------------------------------------
    Algoritmo de Kahn
   ------------------------------------------------------------ */


int ordena_Digrafo(Digrafo* gr, int *lista_ord) { // Implementado com base no algoritmo de busca em largura, com adaptacoes
    if(gr == NULL) return -1;

	int cont = 0;
	int vert_atual, vert_prox;

    Fila* fila;
    fila = (Fila*) cria_fila(gr->num_vert*sizeof(int));

	for(int i = 0; i < gr->num_vert; i++) { // Coloca todos os nós de grau zero na fila
		if(gr->in_grau[i] == 0){ 
			insere_elem_fi(fila, i); //insere elemento no fim da fila e marca o próximo espaço livre
		}
	}   

    if(fila_vazia(fila)){
        for(int i = 0; i < gr->num_vert; i++) {
            lista_ord[i] = -1;
        }

        libera_fila(fila);
        return 1;
    }

    while(!fila_vazia(fila)) { /* enquanto a fila nao eh vazia */
        vert_atual = remove_elem_fi(fila);
        if(gr->visitado[vert_atual]++) {
            break;
        }
        lista_ord[cont++] = vert_atual; 
        for(int i = 0; i < gr->out_grau[vert_atual]; i++) { // percorre cada vizinho do vertice da fila
            vert_prox = gr->vizinhos[vert_atual][i];
            gr->in_grau[vert_prox]--;
            if(gr->in_grau[vert_prox] == 0) insere_elem_fi(fila, vert_prox);
        }
    }

    libera_fila(fila);

    if(cont == gr->num_vert) return 0;

    lista_ord[cont] = -1;
    return 1;
}