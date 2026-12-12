#ifndef FUNC_H_INCLUDED
#define FUNC_H_INCLUDED

typedef struct{
    int id;
    int idUsuario;
    char nome[50];
    char descricao[200];
    char foto[75];// caminho da foto, nao sei como seria implementar isso
    char condicao[50];
    int situacao;
}Brinquedo;

typedef struct{
    int id;
    char nomeUsuario[50];
    char senha[20];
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

void cadastrarUsuario(Usuario *usuario);
int loginUsuario(Usuario *usuario);
int cadastrarBrinquedo(Brinquedo brinquedo, Usuario usuario);
void manifestarInteresse(Proposta proposta);
void fazerNegociacao(Proposta *proposta);
void buscarOportunidade(Proposta proposta);
void gerarCobranca(Emprestimo emprestimo);
void gerarHistorico(Emprestimo emprestimo);
void controlarEmprestimos(Emprestimo emprestimo);
void gerarTabelaDisponibilidade(Brinquedo brinquedo);

#endif // FUNC_H_INCLUDED
