#ifndef FUNC_H_INCLUDED
#define FUNC_H_INCLUDED

typedef struct{
    int id;
    char nome[50];
    char descricao[200];
    char foto[75];//caminho da foto, nao sei como seria implementar isso
    char condicao[50];
    int situacao;
}Brinquedo;

typedef struct{
    int id;
    char nomeUsuario[50];
    int senha;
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
#endif // FUNC_H_INCLUDED
