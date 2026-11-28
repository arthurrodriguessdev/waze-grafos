#ifndef ARVORES_H
#define ARVORES_H

#include "../include/estruturas.h"

No *criarNo(char nome[50], double latitude, double longitude, int id, Ponto* ponto);
int inserirArvore(char nome[50], double latitude, double longitude, int id, No **raiz, Ponto* ponto);
No *buscarArvore(int id, No **raiz);
void mostrarPontos(No *raiz);

#endif