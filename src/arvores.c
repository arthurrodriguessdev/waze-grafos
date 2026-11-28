#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arvores.h"

int inserirArvore(char nome[50], double latitude, double longitude, int id, No **raiz, Ponto* ponto){
    if(!(*raiz)){
        No *novoNo = criarNo(nome, latitude, longitude, id, ponto);
        if(!novoNo){ return 0; }

        (*raiz) = novoNo;
        return 1;
    }

    if(id > (*raiz)->id){
        return inserirArvore(nome, latitude, longitude, id, &(*raiz)->direita, ponto);
    }

    return inserirArvore(nome, latitude, longitude, id, &(*raiz)->esquerda, ponto);
}

No *buscarArvore(int id, No **raiz){
    if(!(*raiz)){
        return NULL;
    }

    if(id == (*raiz)->id){
        return (*raiz);
    }

    if(id > (*raiz)->id){
        return buscarArvore(id, &(*raiz)->direita);
    }

    return buscarArvore(id, &(*raiz)->esquerda);
}

No *criarNo(char nome[50], double latitude, double longitude, int id, Ponto* ponto){
    No *novoNo = malloc(sizeof(No));
    if(!novoNo){ return NULL; }

    strcpy(novoNo->nome, nome);
    novoNo->latitude = latitude;
    novoNo->longitude = longitude;
    novoNo->id = id;
    novoNo->esquerda = NULL;
    novoNo->direita = NULL;
    novoNo->ponto = ponto;
    novoNo->antecessor = NULL;
    return novoNo;
}

void mostrarPontos(No *raiz){
    if(raiz){
        mostrarPontos(raiz->esquerda);
        printf(
            "Ponto: [%d] %s\nLatitude: %.2f\nLongitude: %.2f\n", 
            raiz->id,
            raiz->nome,
            raiz->latitude,
            raiz->longitude
        );
        printf("\n");

        mostrarPontos(raiz->direita);
    }
}