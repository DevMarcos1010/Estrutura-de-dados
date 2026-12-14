#include <stdio.h>
#include <stdlib.h>
#include "FilaEstatica.h"

int josefo(int n, int k) {
	Fila* fi = cria_Fila(n);
	struct aluno *Aluno = malloc(sizeof(struct aluno));
	
	for(int i = 1; i <= n; i++) {
		Aluno->matricula = i;
		insere_Fila(fi, *Aluno);
	}	
	int counter = 0;
	
	while(fi->qtd > 1){
                *Aluno = fi->dados[fi->inicio]; 
		remove_Fila(fi); 
		if(counter != k-1) insere_Fila(fi, *Aluno); 
		counter = (counter +1) % k;
	}

	int mat = fi->dados[fi->inicio];
	free(fi);
	return mat;
}

int main(void) {
	printf("%d", josefo(7, 3));
}
