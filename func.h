#ifndef FUNC_H_INCLUDED
#define FUNC_H_INCLUDED

#include <stdbool.h>
#include <stddef.h>

//situacao brinquedo
#define DISPONIVEL  1
#define NEGOCIACAO  2
#define EMPRESTADO  3

//status proposta
#define PENDENTE 0
#define ACEITA   1
#define RECUSADA 2

//tipo devento do historico
#define CADASTRO    1
#define PROPOSTA    2
#define ACEITE      3
#define EMPRESTIMO  4
#define DEVOLUCAO   5
#define COBRANCA    6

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
    int id;
    int idUsuario;
    char nome[50];
    char descricao[200];
    char foto[75];// caminho da foto, nao sei como seria implementar isso
    char condicao[50];
    int situacao;
}Brinquedo;

typedef struct{
    Data dataInicio;
    Data dataPrevista;
    int id;
    int idBrinquedo;
    int idInteressado;
    int idPertencente;
    char local[75];
    int status;
}Proposta;

typedef struct{
    int id;
    int idProposta;
    Data dataInicio;
    Data dataPrevista;
    Data dataDevolucao;
    bool devolvido;
    int diasAtraso;
    double valorCobranca;
}Emprestimo;


typedef struct{
    int id;
    int tipo;
    int idUsuario;
    int idBrinquedo;

   // double valorProporcional;
    Data cadastro;
    double valor;
}Registro;


//listas
typedef struct{
    void *dados;
    size_t tamanho;
    int quantidade;
    int capacidade;
}Lista;

typedef struct{
    int id;
    int idUsuario;
    int celulas[7][3];
}Disponibilidade;

bool cadastrarUsuario(Lista *usuarios, Usuario *ativo);
bool loginUsuario(Lista *usuarios, Usuario *ativo);
bool cadastrarBrinquedo(Lista *brinquedos, Usuario ativo);
Usuario *buscarUsuarioPorNome(const Lista *usuarios, const char *nome);
int proximoId(const Lista *l);
void exibirBrinquedos(Lista *brinquedos);
bool verDetalhesBrinquedo(Lista *brinquedos, Lista *usuarios);
bool manifestarInteresse(Lista *propostas, Lista *brinquedos, Usuario ativo);
bool fazerNegociacao(Lista *propostas, Lista *brinquedos, Usuario ativo);
bool verPropostasUsuario(Lista *propostas, Lista *brinquedos, Lista *usuarios, Usuario ativo);
bool gerenciarPropostas(Lista *propostas, Lista *emprestimos);
void buscarOportunidade(Proposta proposta);
void gerarCobranca(Emprestimo emprestimo);
void exibiridsemprestimos(Lista *propostas, Lista *brinquedos, Lista *emprestimos);
bool verdetalhesEmprestimo(Lista *emprestimos, Lista *propostas, Lista *brinquedos);
void controlarEmprestimos(Emprestimo emprestimo);
void gerarTabelaDisponibilidade(Lista *disponibilidade, Lista *usuarios, Usuario ativo, int op);
bool lerTexto(const char *rotulo, char *dest, size_t tam);
Disponibilidade *buscarDisponibilidade(Lista *l, int idUsuario);
void exibirTabela(Disponibilidade *d);
void mostrarInterseccao(const Disponibilidade *a, const Disponibilidade *b);
void preencherDisponibilidade(Lista *l, int idUsuario);
//listas
bool criarLista(Lista *l, size_t tamanho);
bool adicionarItem(Lista *l, const void *item);
void liberarLista(Lista *l);
void gerarTabelaDisponibilidade(Lista *disponibilidade, Lista *usuarios, Usuario ativo, int op);
Disponibilidade *buscarDisponibilidade(Lista *l, int idUsuario);
void exibirTabela(Disponibilidade *d);
void mostrarInterseccao(const Disponibilidade *a, const Disponibilidade *b);
void preencherDisponibilidade(Lista *l, int idUsuario);
bool lerTexto(const char *rotulo, char *dest, size_t tam);

//carregamento
bool carregarBrinquedo(Lista *l);
bool gravarBrinquedo(const Lista *l);
bool carregarUsuario(Lista *l);
bool gravarUsuario(const Lista *l);
bool carregarProposta(Lista *l);
bool gravarProposta(const Lista *l);
bool carregarEmprestimo(Lista *l);
bool gravarEmprestimo(const Lista *l);
bool carregarDisponibilidade(Lista *l);
bool gravarDisponibilidade(const Lista *l);

#endif // FUNC_H_INCLUDED
