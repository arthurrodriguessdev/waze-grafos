#ifndef ESTRUTURAS_H
#define ESTRUTURAS_H

typedef struct Ponto Ponto;
typedef struct Aresta Aresta;
typedef struct No No;
typedef struct Grafo Grafo;

typedef struct Ponto{
    long int id;
    struct Aresta *ligacoesCidades;
} Ponto;

typedef struct No{
    char nome[255];
    struct No *esquerda;
    struct No *direita;
    double latitude;
    double longitude;
    long int id;
    Ponto* ponto;
    struct No *antecessor; // Serve apenas para o BFS, sendo possível reconstruir o caminho
} No;

typedef struct Aresta{
    long int idDestino;
    struct Ponto *destino;
    struct Aresta *proximaAresta;
} Aresta;

typedef struct Grafo{
    int quantidadePontos;
    int quantidadeAntecessoresLimpar; // Vai armazenar os nós que tiveram antecessores setados no BFS
    No *raiz;
} Grafo;

#endif