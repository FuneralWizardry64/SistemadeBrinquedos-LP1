#include "func.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int gerarId(FILE *arquivo) {
    char linha[100];
    int id;
    int maiorId = 0;

    rewind(arquivo);

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        if (sscanf(linha, "%d-", &id) == 1) {
            if (id > maiorId) {
                maiorId = id;
            }
        }
    }

    return maiorId + 1;
}

int verificarNomeUsuario(FILE *usuarios, char *nomeDigitado){
    char linha[100];
    char nomeUsuario[50];

    rewind(usuarios);
    while(fgets(linha, sizeof(linha), usuarios) != NULL){
        sscanf(linha, "%*d-%49[^-]", nomeUsuario);
        
        if(strcmp(nomeDigitado, nomeUsuario) == 0){
            printf("Nome de usuario ja cadastrado!\n");
            return 1;
        }
    }
    return 0;
}

void cadastrarUsuario(Usuario *usuario) {
    // abre o arquivo com os dados dos usuarios
    FILE *usuarios = fopen("dados/usuarios.txt", "a+");

    // recebe os dados
    usuario->id = gerarId(usuarios);
    printf("Seja bem vindo, para se cadastrar, favor informe;\n");

    int verificacao = 1;
    while (verificacao != 0){
        printf("Nome usuario: ");
        fgets(usuario->nomeUsuario, sizeof(usuario->nomeUsuario), stdin);
        usuario->nomeUsuario[strcspn(usuario->nomeUsuario, "\n")] = '\0';
        verificacao = verificarNomeUsuario(usuarios, usuario->nomeUsuario);
    }

    printf("Senha: ");
    fgets(usuario->senha, sizeof(usuario->senha), stdin);
    usuario->senha[strcspn(usuario->senha, "\n")] = '\0';


    // verifica se a abertura deu certo
    if (usuarios == NULL){
        printf("Erro ao abrir arquivo!\n");
        return;
    }

    // escreve os dados
    fprintf(usuarios, "%d-%s-%s\n", 
        usuario->id,
        usuario->nomeUsuario,
        usuario->senha
    );

    fclose(usuarios);
 
    printf("Usuario cadastrado com sucesso!\n");
}

int loginUsuario(Usuario *usuario){
    // abre o arquivo com os dados dos usuarios
    FILE *usuarios = fopen("dados/usuarios.txt", "r");
    if (usuarios == NULL){
        printf("Erro no sistema! Favor tentar mais tarde.\n");
        return 1;
    }

    int verificacao = 1;
    while (verificacao != 0){
        rewind(usuarios);
        printf("Nome usuario: ");
        fgets(usuario->nomeUsuario, sizeof(usuario->nomeUsuario), stdin);
        usuario->nomeUsuario[strcspn(usuario->nomeUsuario, "\n")] = '\0';
        
        char linha[100];
        char nomeUsuario[50];
        char senhaUsuario[50];

        while(fgets(linha, sizeof(linha), usuarios) != NULL){
            sscanf(linha, "%*d-%49[^-]", nomeUsuario);//recomendavel adicionar verificaçoes em todos os sscanf e fgets
             
            if(strcmp(usuario->nomeUsuario, nomeUsuario) == 0){ 
                sscanf(linha, "%*d-%*49[^-]-%49s", senhaUsuario);

                printf("Senha: ");
                fgets(usuario->senha, sizeof(usuario->senha), stdin);//faz primeira verificação da senha
                usuario->senha[strcspn(usuario->senha, "\n")] = '\0';
                if (strcmp(usuario->senha, senhaUsuario) == 0){
                    printf("Usuario logado.\n");
                    verificacao = 0;
                    break;
                }//primeiro caso separado dos demais por questões estéticas do printf

                do {
                    printf("Senha incorreta! Favor tentar novamente: ");
                    fgets(usuario->senha, sizeof(usuario->senha), stdin);//faz verificação da senha até que seja digitada corretamente
                    usuario->senha[strcspn(usuario->senha, "\n")] = '\0';
                } while (strcmp(usuario->senha, senhaUsuario) != 0);        
                verificacao = 0;
                break;   
            }
        }

        if(verificacao==1){
            printf("Usuario nao encontrado, tente novamente.\n");
        }
    }
    fclose(usuarios);
    return 0;
}

void cadastrarBrinquedo(Brinquedo brinquedo) {
    printf("Para registrar o brinquedo, favor informe;\nNome:\n");
    fgets(brinquedo.nome, sizeof(brinquedo.nome), stdin);
    printf("Descricao:\n");
    fgets(brinquedo.descricao, sizeof(brinquedo.descricao), stdin);
    printf("Foto(link):\n");
    fgets(brinquedo.foto, sizeof(brinquedo.foto), stdin);
    printf("Condicao:\n");
    fgets(brinquedo.condicao, sizeof(brinquedo.condicao), stdin);
    printf("Situacao:\n");
    scanf("%d", &brinquedo.situacao);
    printf("Brinquedo cadastrado com sucesso!\n");
}

void manifestarInteresse(Proposta proposta) {
    printf("Para manifestar interesse, favor informe;\nPeriodo:\n");
    printf("Dia: ");
    scanf("%d", &proposta.periodo.dia);
    printf("Mes: ");
    scanf("%d", &proposta.periodo.mes);
    printf("Ano: ");
    scanf("%d", &proposta.periodo.ano);
    printf("Local:\n");
    fgets(proposta.local, sizeof(proposta.local), stdin);
    printf("Interesse manifestado com sucesso!\n");
}

void fazerNegociacao(Proposta *proposta) {
    printf("Para marcar o dia para fazer a negociacao, favor informe;\nPeriodo:\n");
    printf("Dia: ");
    scanf("%d", &proposta->periodo.dia);
    printf("Mes: ");
    scanf("%d", &proposta->periodo.mes);
    printf("Ano: ");
    scanf("%d", &proposta->periodo.ano);
    printf("Local:\n");
    fgets(proposta->local, sizeof(proposta->local), stdin);
    printf("Negociacao realizada com sucesso! Favor aguardar a resposta do proprietario.\n");
}

void buscarOportunidade(Proposta proposta) {
    
}

void gerarCobranca(Emprestimo emprestimo) {
    
}

void gerarHistorico(Emprestimo emprestimo){
    printf("a00");
}

void controlarEmprestimos(Emprestimo emprestimo){
    printf("a00");
}

void gerarTabelaDisponibilidade(Brinquedo brinquedo){
    printf("a00");
}