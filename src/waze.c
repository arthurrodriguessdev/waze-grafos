#include "../include/grafos.h"
#include "../include/bfs.h"
#include "../include/geral.h"
#include "../include/arvores.h"
#include <stdlib.h>

int main(){
    Grafo *grafo;
    carregarGrafo(&grafo);

    No **vetorAntecessoresLimpar = malloc(grafo->quantidadePontos * sizeof(No *));
    if(!vetorAntecessoresLimpar){
        printf("Vetor não alocado!");
    }

    No *raiz = grafo->raiz, *noBuscado;
    long int idPontoBuscar, idOrigem, idDestino;
    char opcao = ' ';

    while(opcao != 's'){
        exibirMenu();
        printf("Informe a opção: ");
        scanf(" %c", &opcao);

        switch(opcao){
            case 'p': mostrarPontos(raiz); break;
            case 'r': mostrarRotas(raiz, raiz); break;
            case 'b':
                printf("\nInforme o ID do ponto: ");
                scanf("%ld", &idPontoBuscar);

                noBuscado = buscarArvore(idPontoBuscar, &raiz);
                if(noBuscado){
                    exibirPonto(noBuscado);
                } else{
                    printf("\nPonto não encontrado!\n");
                }

                break;
            case 'm':
                printf("\nInforme o ID do ponto de origem: ");
                scanf("%ld", &idOrigem);

                printf("Informe o ID do ponto de destino: ");
                scanf("%ld", &idDestino);

                encontrarMenorCaminho(
                    &grafo,
                    idOrigem,
                    idDestino,
                    &raiz,
                    vetorAntecessoresLimpar
                );

                break;

            case 's': break;
            default: printf("\n\nOPÇÃO INDISPONÍVEL!\n");
        }
    }

    return 0;
}