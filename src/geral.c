#include <stdio.h>

void lerPrimeiraLinha(FILE *arquivo){
    char linha[255];
    fgets(linha, sizeof(linha), arquivo);
}