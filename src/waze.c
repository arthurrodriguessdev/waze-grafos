#include "../include/grafos.h"
#include "../include/bfs.h"

int main(){
    Grafo *grafo;
    carregarGrafo(&grafo);
    mostrarRotas(grafo->raiz, grafo->raiz);

    encontrarMenorCaminho(grafo->quantidadePontos, 2, 100, &grafo->raiz);
    return 0;
}