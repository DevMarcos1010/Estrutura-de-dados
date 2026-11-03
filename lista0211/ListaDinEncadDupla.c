/* ============================================================
   ListaDinEncadDupla.c
   Estrutura de Dados I - UFPB - Aula 08
   Lista dinamica duplamente encadeada

   Implementacao identica a apresentada nos slides da Aula 08.
   A definicao de struct elemento esta aqui, e nao no .h: e isso
   que torna Lista um tipo opaco. Quem usa a biblioteca enxerga
   apenas Lista* e os prototipos declarados no cabecalho.

   Qualquer funcao nova que precise percorrer a lista no a no
   tem de ser escrita NESTE arquivo, porque e aqui que os campos
   ant, dados e prox sao visiveis.
   ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include "ListaDinEncadDupla.h"

/* Definicao do tipo lista: oculta de quem usa a biblioteca.
   Com struct aluno de 48 bytes, sizeof(Elem) = 64 bytes em uma
   plataforma de 64 bits, contra 56 na lista encadeada simples. */
struct elemento {
    struct elemento *ant;
    struct aluno dados;
    struct elemento *prox;
};
typedef struct elemento Elem;

/* --- resolucao da lista ------------------------------------ */

// Q1 => custo: O(n)
void imprime_lista_inversa(Lista *li) {
    if(li == NULL || *li == NULL) printf("lista vazia");
    Elem *no = *li;

    while(no->prox != NULL) {
        no = no->prox;
    }

    while(no->ant != NULL) {
        printf("%d", no->dados.matricula);
        no = no->ant;
    }
}

// Q2:
int lista_consistente(Lista* li) {
    if(li == NULL) return 0;
    if(*li == NULL) return 1;

    Elem* no = *li;

    if((*li)->ant == NULL){
        while(no->prox != NULL) {
            if(no->prox->ant == no) return 1;
            return 0; 
        }
    }
    return 0;
}

/* Q3:
    a) a funcao verifica se a lista é vazia ou nula e, então, procura
 pelo elemento de matricula mat, faz o elemento anterior apontar para
  o posterior ao encontrado ou, caso contrario, retorna a falha 
    b)  NULL <- | 33 | --------> / | 16 | -> NULL
                        |-XX-| <-

    A funcao lista_consistente() vai falhar de acordo com a segunda
 premissa das listas duplamente encadeadas, na qual o no->prox->ant == no
 para todos os elementos da lista, que nao se cumpre, neste caso.
 */

 // c)
int remove_lista(Lista* li, int mat) {
    if(li == NULL) return 0;
    if((*li) == NULL) return 0;
    Elem* no = *li;
    while(no != NULL && no->dados.matricula != mat)
        no = no->prox;
    if(no == NULL) return 0;
    no->ant->prox = no->prox;
    no->prox->ant = no->ant;
    free(no);
    return 1;
}

// Q4:
// custo: O(n)
int remove_lista_pos(Lista* li, int pos) {
    if(pos <= 0 || li == NULL || *li == NULL) return 0;
    Elem* no = *li;
    int i = 1;

    if(pos == 1) {
        *li = no->prox;
        no->prox->ant = NULL;
        free(no);
        return 1;
    }

    do{
        no = no->prox;
        i++;
    } while(no != NULL && i != pos);

    if(no == NULL) return 0;

    if(no->prox != NULL) no->prox->ant = no->ant;
    no->ant->prox = no->prox;
    free(no);
    return 1;

}

//Q5:
int move_para_inicio(Lista* li, int mat) {
    if(li == NULL || *li == NULL) return 0;
    Elem* no = *li;

    if(mat == (*li)->dados.matricula) return 1;

    do {
        no = no->prox;
    } while(no->dados.matricula != mat && no != NULL);

    if(no == NULL) return 0;

    if(no->prox != NULL) no->prox->ant = no->ant;
    no->ant->prox = no->prox;
    no->prox = *li;
    no->ant = NULL;
    *li = no;
    return 1;
}

// Q6:
int remove_todos(Lista* li, int mat) {
    if(li == NULL || *li == NULL) return 0;
    Elem *no = *li;
    int counter = 0;

    if(no->dados.matricula == mat) { // para no no 1o elemento
        no->prox->ant = NULL;
        *li = no->prox;
        no = no->prox;
        free(no->ant);
    }

    do {
        if(no->dados.matricula == mat) {
            if(no->prox != NULL) no->prox->ant = no->ant;
            no->ant->prox = no->prox;
            no = no->prox;
            free(no->ant);
            counter++;
        } else{
            no = no->prox;
        }

    } while(no != NULL);

    return counter;
}

// Q7:
void inverte_lista(Lista* li) {
    if(li == NULL || *li == NULL) return;
    Elem* no = *li;
    Elem* aux = NULL;
    
    while(no == NULL){
        *li = no->prox;
        aux = no->prox;
        no->prox = no->ant;
        no->ant = no->prox;

        no = no->prox;
    }

    if(lista_consistente(li)) return 1;
    return 0;
    
}
/* Trocar os campos prox e ant inverte a ordem entre dois elementos,
 feito sequencialmente inverte a ordem da lista a partir do primeiro
 elemento, e atualizar paulatinamente o começo da lista marca até onde
 a troca foi feita, até o último elemento. Isso é possivel por que as
 listas duplamente encadeadas permitem que cada elemento conheça seus
 adjacentes*/

// Q8:
// custo: O(n)
int eh_palindromo(Lista* li){
    if(li == NULL) return 0;
    if(*li == NULL || (*li)->prox == NULL) return 1;
    Elem* no = *li;
    Elem* last = no;

    while(last->prox != NULL){
        last = last->prox;
    }

    while(no != last && no->ant != last && last->prox != no) {
        if(last->dados.matricula != no->dados.matricula) return 0; 
        no = no->prox;
        last = last->ant;
    }

    if(no->ant == last || last->prox == no) return 1;
    if(no == last) return 1;
    return 0;
}
/* Esta funcao nao se aplica a lista encadeada simples pela ausencia
 do campo que indica o elemento anterior, que impossibilita percorrer
 a lista de trás para frente.
*/

/* --- criacao e destruicao ---------------------------------- */

Lista* cria_lista(void) {
    Lista* li = (Lista*) malloc(sizeof(Lista));
    if (li != NULL)
        *li = NULL;
    return li;
}

void libera_lista(Lista* li) {
    if (li != NULL) {
        Elem* no;
        while ((*li) != NULL) {
            no = *li;
            *li = (*li)->prox;   /* avanca antes de liberar */
            free(no);
        }
        free(li);                /* libera o bloco do inicio */
    }
}

/* --- informacoes de estado --------------------------------- */

int tamanho_lista(Lista* li) {
    if (li == NULL)
        return 0;
    int cont = 0;
    Elem* no = *li;
    while (no != NULL) {
        cont++;
        no = no->prox;
    }
    return cont;
}

int lista_cheia(Lista* li) {
    (void) li;               /* parametro mantido por simetria com as demais */
    return 0;
}

int lista_vazia(Lista* li) {
    if (li == NULL)
        return 1;            /* lista invalida */
    if (*li == NULL)
        return 1;            /* nenhum elemento alocado */
    return 0;
}

/* --- insercao ---------------------------------------------- */

int insere_lista_inicio(Lista* li, struct aluno al) {
    if (li == NULL) return 0;
    Elem* no = (Elem*) malloc(sizeof(Elem));
    if (no == NULL) return 0;    /* sem memoria: a lista esta cheia */
    no->dados = al;
    no->prox = (*li);
    no->ant = NULL;
    if (*li != NULL)             /* lista nao vazia */
        (*li)->ant = no;         /* o antigo primeiro ganha antecessor */
    *li = no;
    return 1;
}

int insere_lista_final(Lista* li, struct aluno al) {
    if (li == NULL) return 0;
    Elem* no = (Elem*) malloc(sizeof(Elem));
    if (no == NULL) return 0;
    no->dados = al;
    no->prox = NULL;
    if ((*li) == NULL) {         /* lista vazia: insere inicio */
        no->ant = NULL;
        *li = no;
    } else {
        Elem* aux = *li;
        while (aux->prox != NULL) {
            aux = aux->prox;
        }
        aux->prox = no;
        no->ant = aux;
    }
    return 1;
}

int insere_lista_ordenada(Lista* li, struct aluno al) {
    if (li == NULL) return 0;
    Elem* no = (Elem*) malloc(sizeof(Elem));
    if (no == NULL) return 0;
    no->dados = al;
    if ((*li) == NULL) {         /* lista vazia: insere inicio */
        no->prox = NULL;
        no->ant = NULL;
        *li = no;
        return 1;
    }
    else {
        /* O livro declara ante sem valor inicial. A inicializacao com
           NULL nao altera o comportamento e elimina o aviso
           "may be used uninitialized" do gcc com -O2. */
        Elem *ante = NULL, *atual = *li;
        while (atual != NULL &&
               atual->dados.matricula < al.matricula) {
            ante = atual;
            atual = atual->prox;
        }
        if (atual == *li) {      /* insere inicio */
            no->ant = NULL;
            (*li)->ant = no;
            no->prox = (*li);
            *li = no;
        } else {                 /* insere no meio ou no final */
            no->prox = ante->prox;
            no->ant = ante;
            ante->prox = no;
            if (atual != NULL)   /* nao e o ultimo */
                atual->ant = no;
        }
        return 1;
    }
}

/* --- remocao ----------------------------------------------- */

int remove_lista_inicio(Lista* li) {
    if (li == NULL) return 0;
    if ((*li) == NULL) return 0;   /* lista vazia */
    Elem* no = *li;
    *li = no->prox;
    if (no->prox != NULL)          /* existe um seguinte */
        no->prox->ant = NULL;      /* ele passa a ser o primeiro */
    free(no);
    return 1;
}

int remove_lista_final(Lista* li) {
    if (li == NULL) return 0;
    if ((*li) == NULL) return 0;   /* lista vazia */
    Elem* no = *li;
    while (no->prox != NULL)
        no = no->prox;
    if (no->ant == NULL)           /* primeiro e unico */
        *li = no->prox;
    else
        no->ant->prox = NULL;      /* penultimo obtido pelo proprio no */
    free(no);
    return 1;
}

int remove_lista(Lista* li, int mat) {
    if (li == NULL) return 0;
    if ((*li) == NULL) return 0;   /* lista vazia */
    Elem* no = *li;
    while (no != NULL && no->dados.matricula != mat)
        no = no->prox;
    if (no == NULL)                /* chave ausente */
        return 0;
    if (no->ant == NULL)           /* remove o primeiro */
        *li = no->prox;
    else
        no->ant->prox = no->prox;
    if (no->prox != NULL)          /* nao e o ultimo */
        no->prox->ant = no->ant;
    free(no);
    return 1;
}

/* --- busca ------------------------------------------------- */

int busca_lista_pos(Lista* li, int pos, struct aluno *al) {
    if (li == NULL || pos <= 0)
        return 0;
    Elem *no = *li;
    int i = 1;
    while (no != NULL && i < pos) {
        no = no->prox;
        i++;
    }
    if (no == NULL)
        return 0;
    else {
        *al = no->dados;
        return 1;
    }
}

int busca_lista_mat(Lista* li, int mat, struct aluno *al) {
    if (li == NULL)
        return 0;
    Elem *no = *li;
    while (no != NULL && no->dados.matricula != mat)
        no = no->prox;
    if (no == NULL)
        return 0;
    else {
        *al = no->dados;
        return 1;
    }
}
