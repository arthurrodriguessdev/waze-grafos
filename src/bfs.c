#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bfs.h"
#include "arvores.h"

int jaFoiVisitado(long int visitados[], No *verificar, int quantidadeTotalVisitados){
    for(int i = 0; i < quantidadeTotalVisitados; i++){
        if(visitados[i] == verificar->id){
            return 1;
        }
    }

    return 0;
}

void exibirPonto(No *ponto){
    printf("[%ld] %s (LAT: %f, LONG: %f)\n",
        ponto->id,
        ponto->nome,
        ponto->latitude,
        ponto->longitude
    );
}

// Exibindo desempilhando os nós antecessores, na ordem correta
void exibirMenorCaminho(No *pilhaMenorCaminho[], int tamanhoCaminho){
    printf("\n=== MENOR CAMINHO ENCONTRADO ===\n\n");
    for(int i = 0; i < tamanhoCaminho; i++){
        exibirPonto(pilhaMenorCaminho[i]);
    }

    printf("\nQuantidade de pontos necessários: %d\n", tamanhoCaminho);
}

// Empilhando os nós antecessores de trás para frente
void preencherPilhaCaminho(No *pilhaPreencher[], int indicePilha, No *noDestino){
    while(noDestino != NULL){
        pilhaPreencher[indicePilha] = noDestino;
        noDestino = noDestino->antecessor;
        indicePilha--;
    }
}

int descobrirTamanhoCaminho(No *noDestino){
    No *aux = noDestino;
    int tamanhoCaminho = 0;
    while(aux != NULL){
        tamanhoCaminho++;
        aux = aux->antecessor;
    }

    return tamanhoCaminho;
}

// Seta o ponteiro "antecessor" do nó para NULL novamente (após bfs)
void limparAntecessores(No **vetorAntecessoresLimpar, Grafo **grafo){
    for(int i = 0; i < (*grafo)->quantidadeAntecessoresLimpar; i++){
        vetorAntecessoresLimpar[i]->antecessor = NULL;
    }

    (*grafo)->quantidadeAntecessoresLimpar = 0;
}

void encontrarMenorCaminho(Grafo **grafo, long int idOrigem, long int idDestino, No **raiz, No **vetorAntecessoresLimpar){
    limparAntecessores(vetorAntecessoresLimpar, grafo);

    // Busca os pontos para ver se existem
    No *origem = buscarArvore(idOrigem, raiz);
    No *destino = buscarArvore(idDestino, raiz);
    if(!origem || !destino){ 
        printf("\nO ponto de origem OU de destino informado não existe!\n");
        return; 
    }

    No *filaVisitar[(*grafo)->quantidadePontos]; // Fila que armazena os NOS que precisam ser visitados
    long int idVisitados[(*grafo)->quantidadePontos]; // Armazena a lista de IDs de NOS que foram visitados
    int inicio = 0, fim = 0, encontrouDestino = 0;

    filaVisitar[fim] = origem;
    idVisitados[inicio] = origem->id;
    fim++;

    while(inicio < fim){
        No *noProcessar = filaVisitar[inicio];
        inicio++;

        // Se chegou ao destino, processamos os nós que permitiram chegar até o destino
        if(noProcessar->id == idDestino){
            int tamanhoCaminho = descobrirTamanhoCaminho(noProcessar);

            No *pilhaReconstruirCaminho[tamanhoCaminho];
            preencherPilhaCaminho(pilhaReconstruirCaminho, tamanhoCaminho - 1, noProcessar);
            exibirMenorCaminho(pilhaReconstruirCaminho, tamanhoCaminho);
            encontrouDestino = 1;

            return;
        }

        // Pego a lista de adjacência do nó que está sendo processado
        Aresta *arestaBase = noProcessar->ponto->ligacoesCidades;
        while(arestaBase != NULL){
            No *noBuscar = buscarArvore(arestaBase->destino->id, raiz);

            if(noBuscar){
                if(!jaFoiVisitado(idVisitados, noBuscar, fim)){
                    // Se não foi visitado, marco como visitado e para visitar
                    idVisitados[fim] = noBuscar->id;
                    filaVisitar[fim] = noBuscar;
                    
                    // O antecessor é o nó "pai" que tá sendo processado
                    noBuscar->antecessor = noProcessar;

                    // Adicionando no vetor para limpar dps
                    vetorAntecessoresLimpar[(*grafo)->quantidadeAntecessoresLimpar] = noBuscar;
                    (*grafo)->quantidadeAntecessoresLimpar++;
                    fim++;
                }
            }

            arestaBase = arestaBase->proximaAresta;
        }
    }

    if(!encontrouDestino){
        printf("\nNão foi encontrado caminho entre estes dois pontos!\n");
    }
}