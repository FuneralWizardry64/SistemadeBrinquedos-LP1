#include "func.h"
#include <stdio.h>
#include <stdlib.h>

void cadastrarUsuario(Usuario *usuario, int id) {
    usuario->id = id;
    printf("Seja bem vindo, para se cadastrar, favor informe;\nNome:\n");
    fgets(usuario->nome, sizeof(usuario->nome), stdin);
    printf("Senha:\n");
    fgets(usuario->senha, sizeof(usuario->senha), stdin);
    printf("Usuario cadastrado com sucesso!\n");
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
    scanf("%d", &proposta.periodo.dia);
    printf("Mes: ");
    scanf("%d", &proposta.periodo.mes);
    printf("Ano: ");
    scanf("%d", &proposta.periodo.ano);
    printf("Local:\n");
    fgets(proposta.local, sizeof(proposta.local), stdin);
    printf("Negociacao realizada com sucesso! Favor aguardar a resposta do proprietario.\n");
}

void buscarOportunidade(Proposta proposta) {
    
}

void gerarCobranca(Emprestimo emprestimo) {
    
}
