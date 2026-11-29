#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "grafos.h"
#include "geral.h"
#include "arvores.h"

Grafo *criarGrafo(){
    Grafo *novoGrafo = malloc(sizeof(Grafo));
    if(!novoGrafo){ return NULL; }

    // novoGrafo->pontos = NULL;
    novoGrafo->quantidadePontos = 0;
    novoGrafo->raiz = NULL;
    return novoGrafo;
}

void adicionarArestas(Ponto* pontoOrigem, Ponto* pontoDestino){
    Aresta *novaAresta = criarAresta(pontoDestino);
    if(!novaAresta){ return; }

    if (pontoOrigem->ligacoesCidades == NULL) {
        pontoOrigem->ligacoesCidades = novaAresta;
    } else {
        Aresta* arestaBase = pontoOrigem->ligacoesCidades;
        while (arestaBase->proximaAresta != NULL){
            arestaBase = arestaBase->proximaAresta;
        }

        arestaBase->proximaAresta = novaAresta;
    }
}

void carregarArestas(Grafo *grafo){
    FILE* conexoesEntrePontos = fopen("../data/conexoes_entre_pontos.csv", "r");
    if (!conexoesEntrePontos) return;

    lerPrimeiraLinha(conexoesEntrePontos);

    long int pontoIdOrigem = -1, pontoIdDestino = -1;
    while(fscanf(conexoesEntrePontos, "%ld,%ld", &pontoIdOrigem, &pontoIdDestino) == 2){
        No* noOrigem = buscarArvore(pontoIdOrigem, &grafo->raiz);
        No* noDestino = buscarArvore(pontoIdDestino, &grafo->raiz);

        if(noOrigem && noDestino){
            adicionarArestas(noOrigem->ponto, noDestino->ponto);
            adicionarArestas(noDestino->ponto, noOrigem->ponto);
        }
    }

    fclose(conexoesEntrePontos);
}

void carregarGrafo(Grafo **grafo){
    Grafo *novoGrafo = criarGrafo();
    if(!novoGrafo){ return; }

    (*grafo) = novoGrafo;

    FILE *pontosCSV = fopen("../data/pontos_waze.csv", "rb");
    if(!pontosCSV){ return; }

    lerPrimeiraLinha(pontosCSV);
    char linhaCSV[255];
    long int idPontoGravar;
    char nomePontoGravar[255];
    double latitudePontoGravar, longitudePontoGravar;

    while(fgets(linhaCSV, sizeof(linhaCSV), pontosCSV)){
        char *separador = strchr(linhaCSV, ',');
        if(!separador){ continue; }
        *separador = '\0';

        char *nome = separador + 1;
        char *separadorNome;
        char *latitude;
        if(*nome == '"'){
            nome++;
            separadorNome = strchr(nome, '"');
            if(!separadorNome || separadorNome[1] != ','){ continue; }
            *separadorNome = '\0';
            latitude = separadorNome + 2;
        } else {
            separadorNome = strchr(nome, ',');
            if(!separadorNome){ continue; }
            *separadorNome = '\0';
            latitude = separadorNome + 1;
        }

        char *separadorLatitude = strchr(latitude, ',');
        if(!separadorLatitude){ continue; }
        *separadorLatitude = '\0';
        char *longitude = separadorLatitude + 1;
        longitude[strcspn(longitude, "\r\n")] = '\0';

        idPontoGravar = strtol(linhaCSV, NULL, 10);
        strcpy(nomePontoGravar, nome);
        latitudePontoGravar = strtod(latitude, NULL);
        longitudePontoGravar = strtod(longitude, NULL);

        Ponto *novoPontoGravar = criarPonto(idPontoGravar);
        if(!novoPontoGravar){ return; }
        
        int inseriu = inserirArvore(
            nomePontoGravar, 
            latitudePontoGravar, 
            longitudePontoGravar, 
            idPontoGravar, 
            &(*grafo)->raiz,
            novoPontoGravar
        );

        if(inseriu){
            (*grafo)->quantidadePontos++;
        }
    }

    carregarArestas(*grafo);
    fclose(pontosCSV);
}

Aresta *criarAresta(Ponto* destino){
    Aresta *novaAresta = malloc(sizeof(Aresta));
    if(!novaAresta){ return NULL; }

    novaAresta->destino = destino;
    novaAresta->idDestino = novaAresta->destino->id;
    novaAresta->proximaAresta = NULL;
    return novaAresta;
}

void mostrarRotas(No *raiz, No *raizEstatica){
    Ponto *pontoInicial = NULL;
    Aresta *arestaBase = NULL;
    No *noDestino = NULL;

    if(raiz){
        mostrarRotas(raiz->esquerda, raizEstatica);

        pontoInicial = raiz->ponto;
        arestaBase = pontoInicial->ligacoesCidades;
        if(arestaBase){
            printf("Rotas do Ponto: [%ld] %s\n", raiz->id, raiz->nome);

            while(arestaBase != NULL){
                noDestino = buscarArvore(arestaBase->idDestino, &raizEstatica);
                printf("-> [%ld] %s\n", noDestino->id, noDestino->nome);
                arestaBase = arestaBase->proximaAresta;
            }

            printf("\n");
        }

        mostrarRotas(raiz->direita, raizEstatica);
    }
}

Ponto *criarPonto(long int id){
    Ponto *novoPonto = malloc(sizeof(Ponto));
    if(!novoPonto){ return NULL; }

    novoPonto->id = id;
    novoPonto->ligacoesCidades = NULL;
    return novoPonto;
}