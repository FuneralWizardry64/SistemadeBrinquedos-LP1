#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "func.h"

int main()
{
    Proposta *propostas = malloc(sizeof(Proposta) * 2);
    Emprestimo *emprestimos = malloc(sizeof(Emprestimo) * 2);
    Brinquedo *brinquedos = malloc(sizeof(Brinquedo) * 2);

    Usuario usuario_ativo;
    char entrada[10];
    int escolha;
    bool ativo = false;
    escolha = 0;
    while (!ativo) {//sistema em loop até o usuario ficar ativo
        printf("Bem vindo ao sistema de troca de brinquedos!\n");
        printf("Para continuar, favor selecione uma das opcoes abaixo:\n");
        printf("--------------------------------------\n");
        printf("[1] FAZER LOGIN\n");
        printf("[2] NOVO USUARIO\n");
        printf("Selecione uma opcao: ");
        fgets(entrada, sizeof(entrada), stdin);
        escolha = atoi(entrada);
        printf("--------------------------------------\n");
        
        switch (escolha) {
            case 1:
                ativo = loginUsuario(&usuario_ativo);//loginUsuario agora retorna um inteiro, 0 para sucesso e 1 para falha
                break;
            case 2:
                ativo = cadastrarUsuario(&usuario_ativo);
                break;
            default:
                printf("Opcao invalida!\n");
                break;
        }
    }

    int n_brinquedos = 0;
    while (ativo) {
        printf("Usuario logado: %s\n", usuario_ativo.nomeUsuario);
        printf("Para continuar, favor selecione uma das opcoes abaixo:\n");
        printf("--------------------------------------\n");
        printf("[1] CADASTRAR BRINQUEDO\n");
        printf("[2] MANIFESTAR INTERESSE EM UM BRINQUEDO\n");
        printf("[3] FAZER NEGOCIACAO\n");
        printf("[4] BUSCAR OPORTUNIDADE\n");
        printf("[5] GERAR COBRANCA\n");
        printf("[6] GERAR HISTORICO DE EMPRESTIMOS\n");
        printf("[7] CONTROLAR EMPRESTIMOS\n");
        printf("[8] GERAR TABELA DE DISPONIBILIDADE DE UM BRINQUEDO\n");
        printf("[9] SAIR DO SISTEMA\n");
        printf("Selecione uma opcao: ");
        fgets(entrada, sizeof(entrada), stdin);
        escolha = atoi(entrada);
        printf("--------------------------------------\n");

        switch (escolha) {//verificar coerencia do switch case
            case 1:
                if (cadastrarBrinquedo(brinquedos[n_brinquedos], usuario_ativo, n_brinquedos)) {
                    n_brinquedos++;
                }
                break;
            case 2:
                manifestarInteresse(*propostas);//como deve funcionar a manifestação de interesse?
                break;
            case 3:
                fazerNegociacao(propostas);
                break;
            case 4:
                buscarOportunidade(*propostas);
                break;
            case 5:
                gerarCobranca(*emprestimos);
                break;
            case 6:
                gerarHistorico(*emprestimos);
                break;
            case 7:
                controlarEmprestimos(*emprestimos);
                break;
            case 8:
                gerarTabelaDisponibilidade(*brinquedos);
                break;
            case 9:
                ativo = false;
                break;
            default:
                printf("Opcao invalida!\n");
                break;
        }
    }
    return 0;
}
