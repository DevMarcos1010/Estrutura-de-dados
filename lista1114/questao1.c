#include <stdio.h>

#include "FilaEstatica.h"

int main(void) {
	
}
/* 
 Questão 1:
 	a) fi->capacidade: 4

       	Fila *fi = cria_Fila(4); --> ret: *fi ; inicio: 0; final: 0; qtd: 0
	insere_Fila(fi, a5); --> ret: 1; inicio: 0; final: 1; qtd: 1
	insere_Fila(fi, a8); --> ret: 1; inicio: 0; final: 2; qtd: 2
	insere_Fila(fi, a3); --> ret: 1; inicio: 0; final 3; qtd: 3
	remove_Fila(fi); --> ret: 1; inicio: 1; final: 3; qtd: 2
	insere_Fila(fi, a9); --> ret: 1; inicio: 1; final: 0; qtd: 3
	insere_Fila(fi, a7); --> ret: 1; inicio: 1; final: 1; qtd: 4 
	insere_Fila(fi, a1); --> ret: 0; inicio: 1; final: 1; qtd: 4
	remove_Fila(fi); --> ret: 1; inicio: 2; final: 1; qtd: 3
	insere_Fila(fi, a6); --> ret: 1; inicio: 2; final 2; qtd: 4
	consulta_Fila(fi, &al); --> ret: 1; a1 = a3

	b)
	   fim->|_a6_|
		|_a7_|
		|_a9_|
	inicio->|_a3_| --> copiado para a1

	c)
	Posições [0] e [1] foram gravadas mais de uma vez. Essa sobrescrita nas posições indicadas não implica em perda de elementos dentro da fila, para explicar isso,
	vale a pena trazer dois pontos que satisfazem essa afirmação: I) Os elementos que estavam contidos dentro das posições sobrescritas já haviam sido "removidos";
	II) Não há extrapolação de memória alocada quando insere-se um novo elemento. 

	Quando removemos um elemento, não precisamos apagá-lo diretamente da fila, é mais fácil apenas permitir que a posição que ele ocupa possa ser sobrescrita, e atualizar
	o início da fila para o próximo elemento. Dessa maneira, dada uma implementação circular da fila, e da verificação se a fila está cheia, quando sobrescrevemos esta posição com o último elemento da fila, a lógica de ordem dos elementos se mantém, e não há sobrescrita de elementos ativos durante a operação. 	

*/
