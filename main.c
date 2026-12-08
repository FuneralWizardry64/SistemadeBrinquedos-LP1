#include <stdio.h>
#include <stdlib.h>
#include "func.h"

int main()
{
    Usuario *usuarios = malloc(sizeof(Usuario) * 2);
    Proposta *propostas = malloc(sizeof(Proposta) * 2);
    Brinquedo *brinquedos = malloc(sizeof(Brinquedo) * 2);

    Usuario usuario_novo;
    char entrada[10];
    int escolha;

    printf("--------------------------------------\n");
    printf("[1] FAZER LOGIN\n");
    printf("[2] NOVO USUARIO\n");
    printf("Selecione uma opcao: ");
    fgets(entrada, sizeof(entrada), stdin);
    escolha = atoi(entrada);
    printf("--------------------------------------\n");

    if (escolha == 2){
        cadastrarUsuario(&usuario_novo);
    }else{
        printf("Opcao invalida!\n");
    }

    return 0;
}
