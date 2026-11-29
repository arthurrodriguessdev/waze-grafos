#ifndef ARVORES_H
#define ARVORES_H

#include "estruturas.h"

No *criarNo(char nome[255], double latitude, double longitude, long int id, Ponto* ponto);
int inserirArvore(char nome[255], double latitude, double longitude, long int id, No **raiz, Ponto* ponto);
No *buscarArvore(long int id, No **raiz);
void mostrarPontos(No *raiz);

#endif