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


//carregamento e gravacao dos arquivos-brinquedo
bool carregarBrinquedo(Lista *l){
    FILE *f =fopen("dados/brinquedos.txt","r");
    if(f==NULL){
        return true;
    }

    char linha[512];
    while(fgets(linha,sizeof(linha),f)!=NULL){
        Brinquedo b= {0};
        int lidos=sscanf(linha, "%d;%d;%49[^;];%199[^;];%74[^;];%49[^;];%d",
                         &b.id,&b.idUsuario,b.nome,b.descricao,b.foto,b.condicao,&b.situacao);
        if(lidos!=7){
            continue;
        }
        if(!adicionarItem(l,&b)){
            fclose(f);
            return false;
        }
    }
    fclose(f);
    return true;
}

bool gravarBrinquedo(const Lista *l){
    FILE *f=fopen("dados/brinquedos.txt","w");
    if(f==NULL){
        printf("Erro ao gravar brinquedo!\n");
        return false;
    }

    const Brinquedo *v=l->dados;
    for(int i=0;i<l->quantidade;i++){
        fprintf(f,"%d;%d;%s;%s;%s;%s;%d\n",
                 v[i].id, v[i].idUsuario, v[i].nome, v[i].descricao,
                 v[i].foto, v[i].condicao, v[i].situacao);
    }
    fclose(f);
    return true;
}

//carregamento e gravacao dos arquivos - usuarios
bool carregarUsuario(Lista *l){
    FILE *f =fopen("dados/usuarios.txt","r");
    if(f==NULL){
        return true;
    }

    char linha[512];
    while(fgets(linha,sizeof(linha),f)!=NULL){
        Usuario u= {0};
        int lidos=sscanf(linha, "%d;%49[^;];%19[^\n]",
                         &u.id,u.nomeUsuario,u.senha);
        if(lidos!=3){
            continue;
        }
        if(!adicionarItem(l,&u)){
            fclose(f);
            return false;
        }
    }
    fclose(f);
    return true;
}

bool gravarUsuario(const Lista *l){
    FILE *f=fopen("dados/usuarios.txt","w");
    if(f==NULL){
        printf("Erro ao gravar usuarios!\n");
        return false;
    }

    const Usuario *v=l->dados;
    for(int i=0;i<l->quantidade;i++){
        fprintf(f,"%d;%s;%s\n",
                 v[i].id, v[i].nomeUsuario, v[i].senha);
    }
    fclose(f);
    return true;
}

//carregamento e gravacao dos arquivos - propostas
bool carregarProposta(Lista *l){
    FILE *f =fopen("dados/propostas.txt","r");
    if(f==NULL){
        return true;
    }

    char linha[512];
    while(fgets(linha,sizeof(linha),f)!=NULL){
        Proposta p= {0};
        int lidos=sscanf(linha, "%d;%d;%d;%d;%d;%d;%74[^;];%d",
                         &p.id,&p.idBrinquedo,&p.idInteressado,&p.periodo.dia,&p.periodo.mes,&p.periodo.ano,p.local,&p.status);
        if(lidos!=8){
            continue;
        }
        if(!adicionarItem(l,&p)){
            fclose(f);
            return false;
        }
    }
    fclose(f);
    return true;
}

bool gravarProposta(const Lista *l){
    FILE *f=fopen("dados/propostas.txt","w");
    if(f==NULL){
        printf("Erro ao gravar proposta!\n");
        return false;
    }

    const Proposta *v=l->dados;
    for(int i=0;i<l->quantidade;i++){
        fprintf(f,"%d;%d;%d;%d;%d;%d;%s;%d\n",
                 v[i].id, v[i].idBrinquedo, v[i].idInteressado, v[i].periodo.dia,
                 v[i].periodo.mes, v[i].periodo.ano, v[i].local,v[i].status);
    }
    fclose(f);
    return true;
}
//carregamento e gravacao dos arquivos - emprestimos
bool carregarEmprestimo(Lista *l) {
    FILE *f = fopen("dados/emprestimos.txt", "r");
    if (f == NULL) {
        return true;            
    }

    char linha[512];
    while (fgets(linha, sizeof(linha), f) != NULL) {
        Emprestimo e = {0};
        int lidos = sscanf(linha, "%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%lf",
                           &e.id, &e.idProposta,
                           &e.dataInicio.dia, &e.dataInicio.mes, &e.dataInicio.ano,
                           &e.dataPrevista.dia, &e.dataPrevista.mes, &e.dataPrevista.ano,
                           &e.dataDevolucao.dia, &e.dataDevolucao.mes, &e.dataDevolucao.ano,
                           &e.devolvido, &e.diasAtraso, &e.valorCobranca);
        if (lidos != 14) {
            continue;           
        }
        if (!adicionarItem(l, &e)) {
            fclose(f);
            return false;
        }
    }
    fclose(f);
    return true;
}

bool gravarEmprestimo(const Lista *l) {
    FILE *f = fopen("dados/emprestimos.txt", "w");
    if (f == NULL) {
        printf("Erro ao gravar emprestimos!\n");
        return false;
    }

    const Emprestimo *v = l->dados;
    for (int i = 0; i < l->quantidade; i++) {
        fprintf(f, "%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%.2f\n",
                v[i].id, v[i].idProposta,
                v[i].dataInicio.dia, v[i].dataInicio.mes, v[i].dataInicio.ano,
                v[i].dataPrevista.dia, v[i].dataPrevista.mes, v[i].dataPrevista.ano,
                v[i].dataDevolucao.dia, v[i].dataDevolucao.mes, v[i].dataDevolucao.ano,
                v[i].devolvido, v[i].diasAtraso, v[i].valorCobranca);
    }
    fclose(f);
    return true;
}

//carregamento e gravacao dos arquivos - disponibilidade
bool carregarDisponibilidade(Lista *l) {
    FILE *f = fopen("dados/disponibilidades.txt", "r");
    if (f == NULL) {
        return true;            
    }

    char linha[512];
    while (fgets(linha, sizeof(linha), f) != NULL) {
        Disponibilidade d = {0};
        char texto[22];         
        int lidos = sscanf(linha, "%d;%d;%21[01]", &d.id, &d.idUsuario, texto);
        if (lidos != 3 || strlen(texto) != 21) {
            continue;           
        }
        for (int dia = 0; dia < 7; dia++) {
            for (int turno = 0; turno < 3; turno++) {
                d.celulas[dia][turno] = (texto[dia * 3 + turno] == '1');
            }
        }
        if (!adicionarItem(l, &d)) {
            fclose(f);
            return false;       
        }
    }
    fclose(f);
    return true;
}

bool gravarDisponibilidade(const Lista *l) {
    FILE *f = fopen("dados/disponibilidades.txt", "w");
    if (f == NULL) {
        printf("Erro ao gravar disponibilidades!\n");
        return false;
    }

    const Disponibilidade *v = l->dados;
    for (int i = 0; i < l->quantidade; i++) {
        fprintf(f, "%d;%d;", v[i].id, v[i].idUsuario);
        for (int dia = 0; dia < 7; dia++) {
            for (int turno = 0; turno < 3; turno++) {
                fputc(v[i].celulas[dia][turno] ? '1' : '0', f);
            }
        }
        fputc('\n', f);
    }
    fclose(f);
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
        if (sscanf(linha, "%d;", &id) == 1) {
            if (id > maiorId) {
                maiorId = id;
            }
        }
    }

    return maiorId + 1;
}
//vai substituir gerarId
int proximoId(const Lista *l) {
    int maior = 0;
    for (int i = 0; i < l->quantidade; i++) {
        int id = *(const int *)((const char *)l->dados + i * l->tamanho);
        if (id > maior) maior = id;
    }
    return maior + 1;
}
//

bool verificarNomeUsuario(FILE *usuarios, char *nomeDigitado){
    char linha[100];
    char nomeUsuario[50];

    rewind(usuarios);
    while(fgets(linha, sizeof(linha), usuarios) != NULL){
        sscanf(linha, "%*d;%49[^;]", nomeUsuario);
        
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
    fprintf(usuarios, "%d;%s;%s\n", 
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
            sscanf(linha, "%*d;%49[^;]", nomeUsuario);//recomendavel adicionar verificaçoes em todos os sscanf e fgets
             
            if(strcmp(usuario->nomeUsuario, nomeUsuario) == 0){ 
                sscanf(linha, "%*d;%*49[^;];%49s", senhaUsuario);

                printf("Senha: ");
                fgets(usuario->senha, sizeof(usuario->senha), stdin);//faz primeira verificação da senha
                usuario->senha[strcspn(usuario->senha, "\n")] = '\0';
                if (strcmp(usuario->senha, senhaUsuario) == 0){
                    sscanf(linha, "%d;", &usuario->id);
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
    
    brinquedo.situacao = DISPONIVEL;
    // scanf("%d", &brinquedo.situacao);

    brinquedo.idUsuario = usuario.id;

    // escreve os dados
    fprintf(brinquedos, "%d;%d;%s;%s;%s;%s;%d\n", 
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