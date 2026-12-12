#ifndef FUNC_H_INCLUDED
#define FUNC_H_INCLUDED

#include <stdbool.h>

typedef struct{
    int id;
    int idUsuario;
    char nome[50];
    char descricao[200];
    char foto[75];// caminho da foto, nao sei como seria implementar isso
    char condicao[50];
    bool emprestado;
}Brinquedo;

typedef struct{
    int id;
    char nomeUsuario[50];   
    char senha[20];
    int brinquedosCadastrados[50];
}Usuario;

typedef struct{
    int dia;
    int mes;
    int ano;
}Data;

typedef struct{
    Data periodo;
    char local[75];
}Proposta;

typedef struct{
    Data dataInicio;
    Data dataDevolucao;
    int diasAtraso;
}Emprestimo;

/*
typedef struct{
    int id;
    double valorProporcional;
    Data cadastro;
    int tipo;
}Registro;
*/

bool cadastrarUsuario(Usuario *usuario);
bool loginUsuario(Usuario *usuario);
bool cadastrarBrinquedo(Brinquedo brinquedo, Usuario usuario, int n_brinquedos);
void manifestarInteresse(Proposta proposta);
void fazerNegociacao(Proposta *proposta);
void buscarOportunidade(Proposta proposta);
void gerarCobranca(Emprestimo emprestimo);
void gerarHistorico(Emprestimo emprestimo);
void controlarEmprestimos(Emprestimo emprestimo);
void gerarTabelaDisponibilidade(Brinquedo brinquedo);

#endif // FUNC_H_INCLUDED
