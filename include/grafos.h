#ifndef GRAFOS_H
#define GRAFOS_H

#include "estruturas.h"

Grafo *criarGrafo();
void adicionarArestas(Ponto* pontoOrigem, Ponto* pontoDestino);
void carregarArestas(Grafo *grafo);
void carregarGrafo(Grafo **grafo);
Aresta *criarAresta(Ponto* destino);
void mostrarRotas(No *raiz, No *raizEstatica);
Ponto *criarPonto(long int id);

#endif