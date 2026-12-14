# Trabalho final - Estrutura de Dados 1

Nome: Marcos Guilherme  
Matrícula: 20250018092  
Algoritmo escolhido: Ordenação Topológica (Algoritmo de Kahn)  

---
<br>

## Compilação
Para compilar o trabalho, use o comando abaixo:

```bash
gcc -Wall -Wextra -std=c11 Digrafo.c Fila.c main.c -o program
```

## Execução
para executar, digite apenas:

```bash
./program
```

O programa irá construir o grafo direcional fornecido e fazer a ordenação juntamente com a detecção de ciclos

## Exemplos de Entrada e Saída

### Entrada

Como entrada, o programa pode receber uma lista de adjacência e a quantidade de vértices do grafo. Além disso, você deve colocar o valor ```-1``` ao final de cada sublista, ele será o nosso terminador. Ao final, chame ```gerador_Digrafo(int vert, int **lista_adj)``` para criar seu grafo. 
> ATENÇÃO!! O número de vértices declarado deve ser sempre igual ao número de elementos da lista

Como por exemplo:
```c
    // Exemplo 1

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

    Digrafo *gr = gerador_Digrafo(num_vert, lista_adj);
    imprime_Digrafo(gr);
    int lista_ord[num_vert];
    int tem_ciclo = ordena_Digrafo(gr, lista_ord);
    imprime_ordenacao(tem_ciclo, lista_ord, num_vert);

    libera_Digrafo(gr);
    return 0;

```

Outra maneira de submeter as entradas do programa é criando o grafo em ```cria_Digrafo(int num_vert, int grau_max)``` e ir adicionando as arestas, uma de cada vez

Como por exemplo:
```C
    // Exemplo 2

    int num_vert = 4;
    int grau_max = 2;
    Digrafo *gr = cria_Digrafo(num_vert, grau_max);

    insereAresta(gr, 0, 1);
    insereAresta(gr, 1, 2);
    insereAresta(gr, 2, 3);

    imprime_Digrafo(gr);
    int lista_ord[num_vert];
    int tem_ciclo = ordena_Digrafo(gr, lista_ord);
    imprime_ordenacao(tem_ciclo, lista_ord, num_vert);

    libera_Digrafo(gr);
    return 0;

```

### Saída

Uma vez executado o programa ele irá retornar a construção do grafo, e também a ordenação do grafo, junto com a detecção de ciclos.

De acordo com o Exemplo 1, a saída seria assim:
```
------------------------------------------------------------
Grafo Dirigido
------------------------------------------------------------
  0 (in 0) -> (out 3)  1 2 3
  1 (in 1) -> (out 1)  4
  2 (in 1) -> (out 1)  5
  3 (in 2) -> (out 1)  6
  4 (in 1) -> (out 2)  3 7
  5 (in 1) -> (out 1)  6
  6 (in 2) -> (out 1)  7
  7 (in 2) -> (out 0) 

------------------------------------------------------------
Algoritmo de Kahn - Ordenação Topológica
------------------------------------------------------------
  0 -> 1 -> 2 -> 4 -> 5 -> 3 -> 6 -> 7 -> fim

Veredito: Foi possível ordenar o grafo. É um DAG (grafo direcional acíclico)

```
## Link para o vídeo

[👉 Clique aqui 👈](https://drive.google.com/file/d/1PRXTzxK77R8lOdTw6U8E3YGoTFOkrbDk/view?usp=sharing)]
