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
/*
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
}*/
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

bool lerTexto(const char *rotulo, char *dest, size_t tam) {
    printf("%s", rotulo);
    if (fgets(dest, (int)tam, stdin) == NULL) {
        dest[0] = '\0';
        return false;
    }
    char *nl = strchr(dest, '\n');
    if (nl != NULL) {
        *nl = '\0';
    } else {
        int c;                                   // linha maior que o campo: joga o resto fora
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
    for (char *p = dest; *p != '\0'; p++) {
        if (*p == ';') *p = ' ';
    }
    return dest[0] != '\0';
}

Usuario *buscarUsuarioPorNome(const Lista *usuarios, const char *nome) {
    Usuario *v = usuarios->dados;
    for (int i = 0; i < usuarios->quantidade; i++) {
        if (strcmp(v[i].nomeUsuario, nome) == 0) {
            return &v[i];
        }
    }
    return NULL;
}

bool cadastrarUsuario(Lista *usuarios, Usuario *ativo) {
    Usuario novo = {0};
    printf("Seja bem vindo, para se cadastrar, favor informe;\n");

    while (true) {
        if (!lerTexto("Nome usuario (Enter vazio para voltar): ", novo.nomeUsuario, sizeof(novo.nomeUsuario))) {
            return false;
        }
        if (buscarUsuarioPorNome(usuarios, novo.nomeUsuario) == NULL) {
            break;
        }
        printf("Nome de usuario ja cadastrado!\n");
    }

    if (!lerTexto("Senha: ", novo.senha, sizeof(novo.senha))) {
        printf("A senha nao pode ficar vazia!\n");
        return false;
    }

    novo.id = proximoId(usuarios);
    if (!adicionarItem(usuarios, &novo)) {
        printf("Erro de memoria!\n");
        return false;
    }
    *ativo = novo;
    printf("Usuario cadastrado com sucesso!\n");
    return true;
}

bool loginUsuario(Lista *usuarios, Usuario *ativo) {
    char nome[50];
    char senha[20];

    if (!lerTexto("Nome usuario (Enter vazio para voltar): ", nome, sizeof(nome))) {
        return false;
    }
    Usuario *u = buscarUsuarioPorNome(usuarios, nome);
    if (u == NULL) {
        printf("Usuario nao encontrado.\n");
        return false;
    }

    for (int tentativa = 1; tentativa <= 3; tentativa++) {
        lerTexto("Senha: ", senha, sizeof(senha));
        if (strcmp(senha, u->senha) == 0) {
            *ativo = *u;
            return true;
        }
        printf("Senha incorreta! (%d de 3)\n", tentativa);
    }
    return false;
}

bool cadastrarBrinquedo(Lista *brinquedos, Usuario ativo) {
    Brinquedo novo = {0};
    printf("Para registrar o brinquedo, favor informe;\n");

    if (!lerTexto("Nome: ", novo.nome, sizeof(novo.nome)) ||
        !lerTexto("Descricao: ", novo.descricao, sizeof(novo.descricao)) ||
        !lerTexto("Foto(link): ", novo.foto, sizeof(novo.foto)) ||
        !lerTexto("Condicao: ", novo.condicao, sizeof(novo.condicao))) {
        printf("Nenhum campo pode ficar vazio. Cadastro cancelado.\n");
        return false;
    }

    novo.id = proximoId(brinquedos);
    novo.idUsuario = ativo.id;
    novo.situacao = DISPONIVEL;

    if (!adicionarItem(brinquedos, &novo)) {
        printf("Erro de memoria!\n");
        return false;
    }
    printf("Brinquedo cadastrado com sucesso! Situacao: Disponivel\n");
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

void gerarTabelaDisponibilidade(Lista *disponibilidade, Lista *usuarios, Usuario ativo, int op){
    Disponibilidade *d = buscarDisponibilidade(disponibilidade, ativo.id);
    char nome[50];
    switch (op)
    {
        case 1:
            preencherDisponibilidade(disponibilidade, ativo.id);
            gravarDisponibilidade(disponibilidade);
            break;
        case 2:
            if (d == NULL) {
                printf("Sem tabelas\n");
            } else {
                exibirTabela(d);
            }
            break;
        case 3: {
            if (d == NULL) {
                printf("Sem tabela\n");
                break;
            }
            if (!lerTexto("Digite o nome do outro usuario: ", nome, sizeof(nome))) {
                break;
            }
            Usuario *alvo = buscarUsuarioPorNome(usuarios, nome);
            if (alvo == NULL) {
                printf("Usuario nao encontrado.\n");
                break;
            }
            if (alvo->id == ativo.id) {
                printf("Escolha outro usuario para comparar.\n");
                break;
            }
            Disponibilidade *d2 = buscarDisponibilidade(disponibilidade, alvo->id);
            if (d2 == NULL) {
                printf("O usuario possui tabela\n");
                break;
            }
            mostrarInterseccao(d, d2);
            break;
        }
        default:
            break;
    }
}

Disponibilidade *buscarDisponibilidade(Lista *l, int idUsuario){
    int i;
    int quant=l->quantidade;
    Disponibilidade *d=l->dados;
    for(i=0;i<quant;i++){
        if(idUsuario==d[i].idUsuario){
            return &d[i];
        }
    }
    return NULL;
}

void exibirTabela(Disponibilidade *d){
    int i;
    char *dias[7] = {"Seg", "Ter", "Qua", "Qui", "Sex", "Sab", "Dom"};
    printf("\n        Manha   Tarde   Noite\n");
    for(i=0;i<7;i++){
        printf("[%d] %s    %c     %c      %c\n",i+1,dias[i],
                d->celulas[i][0] ? 'X' : '-',
                d->celulas[i][1] ? 'X' : '-',
                d->celulas[i][2] ? 'X' : '-');
            
    }
}

void mostrarInterseccao(const Disponibilidade *a, const Disponibilidade *b){
    char *dias[7]={"Segunda","Terca","Quarta","Quinta","Sexta","Sabado","Damingo"};
    char *turnos[3]={"de manha", "a tarde", "a noite"};
    int i,j;
    Disponibilidade comum ={0};
    int total=0;
    for(i=0;i<7;i++){
        for(j=0;j<3;j++){
            comum.celulas[i][j]=a->celulas[i][j] && b->celulas[i][j];
            if(comum.celulas[i][j]){
                total++;
            }
        }
    }
    if(total==0){
        printf("Nenhum horario em comum\n");
        return;
    }

    exibirTabela(&comum);
    printf("sugestoes:\n");
    for(int i=0;i<7;i++){
        for(int j=0;j<3;j++){
            if(comum.celulas[i][j]){
                printf("  - %s  %s\n",dias[i],turnos[j]);
            }
        }
    }
}

void preencherDisponibilidade(Lista *l, int idUsuario){
    Disponibilidade *d=buscarDisponibilidade(l,idUsuario);
    if(d==NULL){
        Disponibilidade nova = {0};
        nova.id = proximoId(l);
        nova.idUsuario = idUsuario;
        if (!adicionarItem(l, &nova)) {
            printf("Erro de memoria\n");
            return;
        }
        d = buscarDisponibilidade(l, idUsuario);
    }

    char entrada[16];

    while (true) {
        exibirTabela(d);

        lerTexto("Dia (1-7, 0 ou Enter para terminar) ", entrada, sizeof(entrada));
        int dia = atoi(entrada);
        if (dia == 0) {
            break;
        }
        if (dia < 1 || dia > 7) {
            printf("Dia invalido.\n");
            continue;
        }

        lerTexto("Turno (1=Manha, 2=Tarde, 3=Noite) ", entrada, sizeof(entrada));
        int turno = atoi(entrada);
        if (turno < 1 || turno > 3) {
            printf("Turno invalido.\n");
            continue;
        }

        d->celulas[dia - 1][turno - 1] = !d->celulas[dia - 1][turno - 1];
    }

}