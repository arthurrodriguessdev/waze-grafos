#ifndef BFS_H
#define BFS_H
#include "estruturas.h"

int jaFoiVisitado(long int visitados[], No *verificar, int quantidadeTotalVisitados);
void exibirPonto(No *ponto);
void exibirMenorCaminho(No *pilhaMenorCaminho[], int tamanhoCaminho);
void preencherPilhaCaminho(No *pilhaPreencher[], int indicePilha, No *noDestino);
int descobrirTamanhoCaminho(No *noDestino);
void encontrarMenorCaminho(Grafo **grafo, long int idOrigem, long int idDestino, No **raiz, No **vetorAntecessoresLimpar);
void limparAntecessores(No **vetorAntecessoresLimpar, Grafo **grafo);

#endif