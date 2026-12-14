#include <stdio.h>
#include <stdlib.h>
#include "PilhaSequencial.h"

/*
	a) Sequencia:   | I(1) | I(2)  | R(2)  | I(3)  | I(4)  |  R(4) |  R(3) |  R(1)
	   
	    Pilha:       |_1_| > |_2_| > |_1_| > |_3_| > |_4_| > |_3_| > |_1_| > |___|
				 |_1_|   	 |_1_|	 |_3_|   |_1_|  
							 |_1_|   

	b) A sequencia 3, 1, 4, 2 não é possível pois, para remover o elemento 1 da pilha,
	 teria que remover primeiro o elemento 2, que foi sobreposto a esse, quebrando a 
	 regra da LIFO de desempilhamento.

	c) vide código abaixo

	d) Não precisa alocar uma estrutura de pilha, se apenas contarmos quantos elementos 
	teremos na pilha, precisamos apenas observar o caso em que tentaremos remover 
	elementos de uma pilha vazia, nesse caso: 'count_insert' é alterado de acordo com a
	quantidade de elementos presentes atualmente na pilha, e retornará 0 se ele for igual
	a zero e temos um comando e remoção juntos. 
*/

int sequencia_valida(const char *s) {
	int count_insert = 0;

	while(*s != "\0") {
		if(*s == "I") count_insert++;
		if(*s == "R" && count_insert == 0) {
			 return 0; 
		} else {
			count_insert--;
		}	
	}
	return 1;
}


int main(void) {
	
}
