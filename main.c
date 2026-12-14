#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "func.h"

//gcc *.c -o main.exe
//main.exe
int main() {
    Lista usuarios, brinquedos, propostas, emprestimos, disponibilidade;
    if(!criarLista(&usuarios,sizeof(Usuario)) ||
        !criarLista(&brinquedos,sizeof(Brinquedo)) ||
        !criarLista(&propostas,sizeof(Proposta)) ||
        !criarLista(&emprestimos,sizeof(Emprestimo)) ||
        !criarLista(&disponibilidade,sizeof(Disponibilidade))){
        return 1;
    }
    if (!carregarBrinquedo(&brinquedos)||!carregarUsuario(&usuarios)||!carregarProposta(&propostas)||!carregarEmprestimo(&emprestimos)||!carregarDisponibilidade(&disponibilidade)) {
       printf("Erro ao carregar brinquedos!\n");
        return 1;
    }   

    Usuario usuario_ativo;
    char entrada[10];
    int escolha;
    bool ativo = false;
    escolha = 0;
    while (!ativo) {//sistema em loop até o usuario ficar ativo
        printf("Bem vindo ao sistema de troca de brinquedos!\n");
        printf("Para continuar, favor selecione uma das opcoes abaixo:\n");
        printf("--------------------------------------\n");
        printf("[0] SAIR DO SISTEMA\n");
        printf("[1] FAZER LOGIN\n");
        printf("[2] NOVO USUARIO\n");
        printf("Selecione uma opcao: ");
        fgets(entrada, sizeof(entrada), stdin);
        escolha = atoi(entrada);
        printf("--------------------------------------\n");
        
        switch (escolha) {
            case 1:
                ativo = loginUsuario(&usuarios,&usuario_ativo);//loginUsuario agora retorna um inteiro, 0 para sucesso e 1 para falha
                break;
            case 2:
                ativo = cadastrarUsuario(&usuarios,&usuario_ativo);
                if(ativo) gravarUsuario(&usuarios);
                break;
            case 0:
                return 0;
            default:
                printf("Opcao invalida!\n");
                break;
        }
    }
    printf("Usuario logado: %s\n", usuario_ativo.nomeUsuario);

    //int n_brinquedos = 0;
    //Brinquedo temp_brinquedo ={0};
    while (ativo) {
        printf("Para continuar, favor selecione uma das opcoes abaixo:\n");
        printf("--------------------------------------\n");
        printf("[0] SAIR DO SISTEMA\n");
        printf("[1] CADASTRAR BRINQUEDO\n");
        printf("[2] VER BRINQUEDOS\n");
        printf("[3] VER PROPOSTAS\n");
        printf("[4] FINALIZAR EMPRESTIMO\n");
        printf("[5] GERAR COBRANCA\n");
        printf("[6] GERAR HISTORICO DE EMPRESTIMOS\n");
        printf("[7] BUSCAR OPORTUNIDADE\n");
        printf("[8] DISPONIBILIDADE DE UM BRINQUEDO\n");
        printf("Selecione uma opcao: ");
        fgets(entrada, sizeof(entrada), stdin);
        escolha = atoi(entrada);
        printf("--------------------------------------\n");

        switch (escolha) {//verificar coerencia do switch case
            case 1:
                if (cadastrarBrinquedo(&brinquedos, usuario_ativo)) {
                    gravarBrinquedo(&brinquedos);
                }
                break;
            case 2:
                exibirBrinquedos(&brinquedos);
                exibirbrinquedospornome(&brinquedos);
                if(verDetalhesBrinquedo(&brinquedos, &usuarios)){
                    manifestarInteresse(&propostas, &brinquedos, usuario_ativo);
                    gravarProposta(&propostas);
                }
                break;
                case 3:
                if(verPropostasUsuario(&propostas, &brinquedos, &usuarios, usuario_ativo)){
                    gerenciarPropostas(&propostas, &emprestimos);
                }
                gravarProposta(&propostas);
                gravarEmprestimo(&emprestimos);
                break;
            case 4:
                if(verEmprestimosporUsuario(&propostas, &brinquedos, &emprestimos, usuario_ativo)){
                    finalizarEmprestimo(&emprestimos);
                }
                break;
            case 5:
                gerarCobranca(*(Emprestimo *)emprestimos.dados);
                break;
            case 6:
                exibiridsemprestimos(&propostas, &brinquedos, &emprestimos);
                while(verdetalhesEmprestimo(&emprestimos, &propostas, &brinquedos));
                break;
            case 7:
                controlarEmprestimos(*(Emprestimo *)emprestimos.dados);
                break;
            case 8:{
                char entradaDisp[16];
                int opDisponibilidade;
                do{
                    printf("[1] PREENCHER OU EDITAR TABELA\n");
                    printf("[2] VISUALIZAR TABELA\n");
                    printf("[3] COMPARAR TABELA\n");
                    printf("[0] VOLTAR\n");
                    if (fgets(entradaDisp, sizeof(entradaDisp), stdin) == NULL) {
                        break;
                    }
                    opDisponibilidade = atoi(entradaDisp);
                    gerarTabelaDisponibilidade(&disponibilidade,&usuarios,usuario_ativo,opDisponibilidade);
                }while(opDisponibilidade!=0);
                break;
            }
            case 0:
                ativo = false;
                break;
            default:
                printf("Opcao invalida!\n");
                break;
        }
    }


    gravarUsuario(&usuarios);
    gravarBrinquedo(&brinquedos);
    gravarProposta(&propostas);
    gravarEmprestimo(&emprestimos);
    gravarDisponibilidade(&disponibilidade);

    liberarLista(&usuarios);
    liberarLista(&brinquedos);
    liberarLista(&propostas);
    liberarLista(&emprestimos);
    liberarLista(&disponibilidade);
    return 0;
}
