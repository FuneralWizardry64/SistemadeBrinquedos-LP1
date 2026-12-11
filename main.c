#include <stdio.h>
#include <stdlib.h>
#include "func.h"

int main()
{
    Usuario *usuarios = malloc(sizeof(Usuario) * 2);
    Proposta *propostas = malloc(sizeof(Proposta) * 2);
    Brinquedo *brinquedos = malloc(sizeof(Brinquedo) * 2);

    Usuario usuario_ativo;
    char entrada[10];
    int escolha;
    while (escolha != 1 && escolha != 2){//sistema em loop até o usuario decidir sair
        printf("Bem vindo ao sistema de troca de brinquedos!\n");
        printf("Para continuar, favor selecione uma das opcoes abaixo:\n");
        printf("--------------------------------------\n");
        printf("[0] SAIR\n");
        printf("[1] FAZER LOGIN\n");
        printf("[2] NOVO USUARIO\n");
        printf("Selecione uma opcao: ");
        fgets(entrada, sizeof(entrada), stdin);
        escolha = atoi(entrada);
        printf("--------------------------------------\n");
        
        switch (escolha) {
            case 1:
                loginUsuario(&usuario_ativo);
                break;
            case 2:
                cadastrarUsuario(&usuario_ativo);
                break;
            default:
                printf("Opcao invalida!\n");
                break;
        }
    }
    return 0;
}
