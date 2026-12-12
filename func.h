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
    //removido o ids do brinquedo no pai, se quiser saber os brinquedos que cada pai tem, basta buscar no idUsuario de brinquedo
}Usuario;

typedef struct{
    int dia;
    int mes;
    int ano;
}Data;

typedef struct{
    Data periodo;
    int id;
    int idBrinquedo;
    int idInteressado;
    char local[75];
    int status;
}Proposta;

typedef struct{
    int id;
    int idProposta;
    Data dataInicio;
    Data dataPrevista;
    Data dataDevolucao;
    int devolvido;
    int diasAtraso;
    double valorCobrança;
}Emprestimo;


typedef struct{
    int id;
    int tipo;
    int idUsuario;
    int idBrinquedo;

   // double valorProporcional;
    Data cadastro;
    int valor;
}Registro;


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
