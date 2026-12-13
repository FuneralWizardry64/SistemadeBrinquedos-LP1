#include "func.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

bool criarLista(Lista *l,size_t tamanho){
    l->tamanho=tamanho;
    l->quantidade=0;
    l->capacidade=4;
    l->dados=malloc(l->capacidade * tamanho);
    if(l->dados==NULL){
        l->capacidade=0;
        return false;
    }
    return true;
}

bool adicionarItem(Lista *l, const void *item){
    if(l->quantidade == l->capacidade){
       int novaCap;
       if(l->capacidade==0){
        novaCap=4;
       }else{
        novaCap=l->capacidade*2;
       }
       void *tmp=realloc(l->dados,novaCap*l->tamanho);
       if(tmp==NULL){
        return false;
       }
       l->dados=tmp;
       l->capacidade=novaCap;
    }
    memcpy((char *)l->dados+l->quantidade *l->tamanho, item, l->tamanho);
    l->quantidade++;
    return true;
}

void liberarLista(Lista *l){
    free(l->dados);
    l->dados=NULL;
    l->quantidade=0;
    l->capacidade=0;
}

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

bool verificarNomeUsuario(FILE *usuarios, char *nomeDigitado){
    char linha[100];
    char nomeUsuario[50];

    rewind(usuarios);
    while(fgets(linha, sizeof(linha), usuarios) != NULL){
        sscanf(linha, "%*d-%49[^-]", nomeUsuario);
        
        if(strcmp(nomeDigitado, nomeUsuario) == 0){
            printf("Nome de usuario ja cadastrado!\n");
            return false;
        }
    }
    return true;
}

bool cadastrarUsuario(Usuario *usuario) {
    // abre o arquivo com os dados dos usuarios
    FILE *usuarios = fopen("dados/usuarios.txt", "a+");
    if (usuarios == NULL){
        printf("Erro no sistema! Favor tentar mais tarde.\n");
        return false;
    }

    // recebe os dados
    usuario->id = gerarId(usuarios);
    printf("Seja bem vindo, para se cadastrar, favor informe;\n");

    do{
        printf("Nome usuario: ");
        fgets(usuario->nomeUsuario, sizeof(usuario->nomeUsuario), stdin);
        usuario->nomeUsuario[strcspn(usuario->nomeUsuario, "\n")] = '\0'; 
    } while (!verificarNomeUsuario(usuarios, usuario->nomeUsuario));

    printf("Senha: ");
    fgets(usuario->senha, sizeof(usuario->senha), stdin);
    usuario->senha[strcspn(usuario->senha, "\n")] = '\0';


    // verifica se a abertura deu certo
    if (usuarios == NULL){
        printf("Erro ao abrir arquivo!\n");
        return false;
    }

    // escreve os dados
    fprintf(usuarios, "%d-%s-%s\n", 
        usuario->id,
        usuario->nomeUsuario,
        usuario->senha
    );
 
    printf("Usuario cadastrado com sucesso!\n");
    
    fclose(usuarios);
    return true;
}

bool loginUsuario(Usuario *usuario){
    // abre o arquivo com os dados dos usuarios
    FILE *usuarios = fopen("dados/usuarios.txt", "r");
    if (usuarios == NULL){
        printf("Erro no sistema! Favor tentar mais tarde.\n");
        return false;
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
                    sscanf(linha, "%d-", &usuario->id);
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
    return true;
}

bool cadastrarBrinquedo(Brinquedo brinquedo, Usuario usuario, int n_brinquedos) {
    // abri o arquivo brinquedos.txt
    FILE *brinquedos = fopen("dados/brinquedos.txt", "a+");
    if (brinquedos == NULL){
        printf("Erro no sistema! Favor tentar mais tarde.\n");
        return false;
    }
    brinquedo.id = gerarId(brinquedos);

    // entrada de dados
    printf("Para registrar o brinquedo, favor informe;\nNome: ");
    fgets(brinquedo.nome, sizeof(brinquedo.nome), stdin);
    brinquedo.nome[strcspn(brinquedo.nome, "\n")] = '\0';
    
    printf("Descricao: ");
    fgets(brinquedo.descricao, sizeof(brinquedo.descricao), stdin);
    brinquedo.descricao[strcspn(brinquedo.descricao, "\n")] = '\0';
    
    printf("Foto(link): ");
    fgets(brinquedo.foto, sizeof(brinquedo.foto), stdin);
    brinquedo.foto[strcspn(brinquedo.foto, "\n")] = '\0';
    
    printf("Condicao: ");
    fgets(brinquedo.condicao, sizeof(brinquedo.condicao), stdin);
    brinquedo.condicao[strcspn(brinquedo.condicao, "\n")] = '\0';
    
    brinquedo.situacao = 1;
    // scanf("%d", &brinquedo.situacao);

    brinquedo.idUsuario = usuario.id;

    // escreve os dados
    fprintf(brinquedos, "%d-%d-%s-%s-%s-%s-%d\n", 
        brinquedo.id,
        brinquedo.idUsuario,
        brinquedo.nome,
        brinquedo.descricao,
        brinquedo.foto,
        brinquedo.condicao,
        brinquedo.situacao
    );
   // usuario.brinquedosCadastrados[n_brinquedos] = brinquedo.id;

    printf("Brinquedo cadastrado com sucesso!\n");

    fclose(brinquedos);
    return true;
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
    printf("Essa função ainda não foi feita.");
}

void gerarCobranca(Emprestimo emprestimo) {
    printf("Essa função ainda não foi feita.");
}

void gerarHistorico(Emprestimo emprestimo){
    printf("Essa função ainda não foi feita.");
}

void controlarEmprestimos(Emprestimo emprestimo){
    printf("Essa função ainda não foi feita.");
}

void gerarTabelaDisponibilidade(Brinquedo brinquedo){
    printf("Essa função ainda não foi feita.");
}