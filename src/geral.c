#include <stdio.h>

void lerPrimeiraLinha(FILE *arquivo){
    char linha[255];
    fgets(linha, sizeof(linha), arquivo);
}

void exibirMenu(){
    printf("\n");
    printf("p - Exibir pontos\n");
    printf("r - Exibir rotas\n");
    printf("b - Buscar ponto por ID\n");
    printf("m - Encontrar caminho entre 2 pontos\n");
    printf("s - Sair\n");
    printf("\n");
}