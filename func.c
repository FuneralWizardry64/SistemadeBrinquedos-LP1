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
    memcpy((char *)l->dados+((l->quantidade*l->tamanho)*sizeof(char)), item, l->tamanho);
    l->quantidade++;
    return true;
}

//carregamento e gravacao dos arquivos-brinquedo
bool carregarBrinquedo(Lista *l){
    FILE *f =fopen("dados/brinquedos.csv","r");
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
    FILE *f=fopen("dados/brinquedos.csv","w");
    if(f==NULL){
        printf("Erro ao gravar brinquedo!\n");
        return false;
    }

    fprintf(f, "id;idUsuario;nome;descricao;foto;condicao;situacao\n");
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
    FILE *f =fopen("dados/usuarios.csv","r");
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
    FILE *f=fopen("dados/usuarios.csv","w");
    if(f==NULL){
        printf("Erro ao gravar usuarios!\n");
        return false;
    }

    fprintf(f, "id;nomeUsuario;senha\n");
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
    FILE *f =fopen("dados/propostas.csv","r");
    if(f==NULL){
        return true;
    }

    char linha[512];
    while(fgets(linha,sizeof(linha),f)!=NULL){
        Proposta p= {0};
        int lidos=sscanf(linha, "%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%74[^;];%d",
                         &p.id,&p.idBrinquedo,&p.idInteressado,&p.idPertencente,&p.dataInicio.dia,&p.dataInicio.mes,&p.dataInicio.ano,&p.dataPrevista.dia,&p.dataPrevista.mes,&p.dataPrevista.ano,p.local,&p.status);
        if(lidos!=12){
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
    FILE *f=fopen("dados/propostas.csv","w");
    if(f==NULL){
        printf("Erro ao gravar proposta!\n");
        return false;
    }

    fprintf(f, "id;idBrinquedo;idInteressado;idPertencente;diaInicio;mesInicio;anoInicio;diaPrevista;mesPrevista;anoPrevista;local;status\n");
    const Proposta *v=l->dados;
    for(int i=0;i<l->quantidade;i++){
        fprintf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%s;%d\n",
                 v[i].id, v[i].idBrinquedo, v[i].idInteressado, v[i].idPertencente, v[i].dataInicio.dia,
                 v[i].dataInicio.mes, v[i].dataInicio.ano, v[i].dataPrevista.dia,
                 v[i].dataPrevista.mes, v[i].dataPrevista.ano, v[i].local,v[i].status);
    }
    fclose(f);
    return true;
}

//carregamento e gravacao dos arquivos - emprestimos
bool carregarEmprestimo(Lista *l) {
    FILE *f = fopen("dados/emprestimos.csv", "r");
    if (f == NULL) {
        return true;            
    }

    char linha[512];
    while (fgets(linha, sizeof(linha), f) != NULL) {
        Emprestimo e = {0};
        int devolvido;
        int lidos = sscanf(linha, "%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%lf",
                           &e.id, &e.idProposta,
                           &e.dataInicio.dia, &e.dataInicio.mes, &e.dataInicio.ano,
                           &e.dataPrevista.dia, &e.dataPrevista.mes, &e.dataPrevista.ano,
                           &e.dataDevolucao.dia, &e.dataDevolucao.mes, &e.dataDevolucao.ano,
                           &devolvido, &e.diasAtraso, &e.valorCobranca);
        if (lidos != 14) {
            continue;           
        }
        e.devolvido = (devolvido != 0);
        if (!adicionarItem(l, &e)) {
            fclose(f);
            return false;
        }
    }
    fclose(f);
    return true;
}

bool gravarEmprestimo(const Lista *l) {
    FILE *f = fopen("dados/emprestimos.csv", "w");
    if (f == NULL) {
        printf("Erro ao gravar emprestimos!\n");
        return false;
    }

    fprintf(f, "id;idProposta;diaInicio;mesInicio;anoInicio;diaPrevista;mesPrevista;anoPrevista;diaDevolucao;mesDevolucao;anoDevolucao;devolvido;diasAtraso;valorCobranca\n");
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
    FILE *f = fopen("dados/disponibilidades.csv", "r");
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
    FILE *f = fopen("dados/disponibilidades.csv", "w");
    if (f == NULL) {
        printf("Erro ao gravar disponibilidades!\n");
        return false;
    }

    fprintf(f, "id;idUsuario;celulas\n");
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

// Le uma linha, tira o '\n', troca ';' por espaco e descarta o que passar do limite.
// Devolve false se ficou vazia.
static bool lerTexto(const char *rotulo, char *dest, size_t tam) {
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

Brinquedo *buscarBrinquedoPorId(const Lista *brinquedos, int id) {
    Brinquedo *B = brinquedos->dados;
    for (int i = 0; i < brinquedos->quantidade; i++) {
        if (B[i].id == id) {
            return &B[i];
        }
    }
    return NULL;
}

Proposta *buscarPropostaPorId(const Lista *propostas, int id) {
    Proposta *P = propostas->dados;
    for (int i = 0; i < propostas->quantidade; i++) {
        if (P[i].id == id) {
            return &P[i];
        }
    }
    return NULL;
}

Emprestimo *buscarEmprestimoPorId(const Lista *emprestimos, int id) {
    Emprestimo *E = emprestimos->dados;
    for (int i = 0; i < emprestimos->quantidade; i++) {
        if (E[i].id == id) {
            return &E[i];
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

// exibe uma lista de brinquedos na tela
void exibirBrinquedos(Lista *brinquedos){
    Brinquedo *dados = brinquedos->dados;
    Brinquedo brinquedo;
    printf("Lista de Brinquedos\n");
    printf("--------------------------------------\n");
    for(int i=0; i<brinquedos->quantidade; i++){
        brinquedo = dados[i];
        printf("[%d] %s\n", brinquedo.id ,brinquedo.nome);
    }
    printf("--------------------------------------\n");
}

bool verDetalhesBrinquedo(Lista *brinquedos){//pode-se transdormar em loop para ver detalhes de varios brinquedos, mas por enquanto vai ser apenas um
    char id_procurado[10];

    // digita o id do brinquedo a ser buscado
    if (!lerTexto("Qual brinquedo voce deseja ver os detalhes (digite o id; digite 0 para voltar): ", id_procurado, sizeof(int))) {
        return false;
    }
    
    // busca pelo id o brinquedo
    Brinquedo *brinquedo = buscarBrinquedoPorId(brinquedos, atoi(id_procurado));
    if (brinquedo == NULL) {
        printf("Brinquedo nao encontrado.\n");
        return false;
    }
    
    // exibe as informações
    printf("--------------------------------------\n");
    printf("Id: %d\n", brinquedo->id);
    printf("Ofertante: %d\n", brinquedo->idUsuario);
    printf("Nome: %s\n", brinquedo->nome);
    printf("Descricao: %s\n", brinquedo->descricao);
    printf("Condicao: %s\n", brinquedo->condicao);
    printf("Foto: %s\n", brinquedo->foto);
    return true;
}

bool manifestarInteresse(Lista *propostas, Usuario ativo) {
    char escolha[2];
    printf("--------------------------------------\n");
    if(!lerTexto("Deseja manifestar interesse nesse brinquedo [S/N]: ", escolha, sizeof(escolha))) {
        return false;
    }
    
    if(strcmp(escolha, "S") == 0){
        fazerNegociacao(propostas, ativo);
    }
}

bool fazerNegociacao(Lista *propostas, Usuario ativo) {
    Proposta nova = {0};
    printf("Para marcar o dia para fazer a negociacao, favor informe;\n");

    char id[10], dia[10], mes[10], ano[10];
    
    if (!lerTexto("Id do brinquedo: ", id, sizeof(id)) ||
        !lerTexto("Dia: ", dia, sizeof(dia)) || 
        !lerTexto("Mes: ", mes, sizeof(mes)) ||
        !lerTexto("Ano: ", ano, sizeof(ano)) ||
        !lerTexto("Local: ", nova.local, sizeof(nova.local))){
        return false;
    }

    nova.id = proximoId(propostas);
    nova.idBrinquedo = (int) strtol(id, NULL, 10);
    nova.idInteressado = ativo.id;
    nova.dataInicio.dia = (int) strtol(dia, NULL, 10);
    nova.dataInicio.mes = (int) strtol(mes, NULL, 10);
    nova.dataInicio.ano = (int) strtol(ano, NULL, 10);

    if (!adicionarItem(propostas, &nova)) {
        printf("Erro de memoria!\n");
        return false;
    }

    gravarProposta(propostas);

    printf("Negociacao realizada com sucesso! Favor aguardar a resposta do proprietario.\n");
}

void buscarOportunidade(Proposta proposta) {
    printf("Essa função ainda não foi feita.");
}

void gerarCobranca(Emprestimo emprestimo) {
    printf("Essa função ainda não foi feita.");
}

void exibiridsemprestimos(Lista *propostas, Lista *brinquedos, Lista *emprestimos){
    Emprestimo *dados = emprestimos->dados;
    if (dados == NULL || emprestimos->quantidade == 0) {
        printf("Nenhum emprestimo encontrado.\n");
        return;
    }
    Emprestimo emprestimo;
    printf("Lista de Emprestimos feitos\n");
    printf("--------------------------------------\n");
    for(int i=0; i<emprestimos->quantidade; i++){
        emprestimo = dados[i];
        Proposta *proposta = buscarPropostaPorId(propostas, emprestimo.idProposta);
        if (proposta == NULL) {
            printf("Proposta nao encontrada para o emprestimo com id: %d\n", emprestimo.id);
            continue;
        }
        Brinquedo *brinquedo = buscarBrinquedoPorId(brinquedos, proposta->idBrinquedo);
        if (brinquedo == NULL) {
            printf("Brinquedo nao encontrado para o emprestimo com id: %d\n", emprestimo.id);
            continue;
        }
        printf("[%d] %s\n", emprestimo.id ,brinquedo->nome);//nome brinquedo
    }
    printf("--------------------------------------\n");
}

bool verdetalhesEmprestimo(Lista *emprestimos, Lista *propostas, Lista *brinquedos) {
    char id_procurado[10];

    // digita o id do emprestimo a ser buscado
    if (!lerTexto("Qual emprestimo voce deseja ver os detalhes (digite o id; digite 0 para voltar): ", id_procurado, sizeof(int))) {
        return false;
    }
    
    // busca pelo id o emprestimo
    Emprestimo *emprestimo = buscarEmprestimoPorId(emprestimos, atoi(id_procurado));
    if (emprestimo == NULL) {
        printf("Emprestimo nao encontrado.\n");
        return false;
    }
    Proposta *proposta = buscarPropostaPorId(propostas, emprestimo->idProposta);
    if (proposta == NULL) {
        printf("Proposta nao encontrada.\n");
        return false;
    }
    Brinquedo *brinquedo = buscarBrinquedoPorId(brinquedos, proposta->idBrinquedo);
    if (brinquedo == NULL) {
        printf("Brinquedo nao encontrado.\n");
        return false;
    }

    
    // exibe as informações
    printf("--------------------------------------\n");
    printf("Id: %d\n", emprestimo->id);
    printf("Id Proposta: %d\n", proposta->id);
    printf("Id Brinquedo: %d\n", brinquedo->id);
    printf("Nome Brinquedo: %s\n", brinquedo->nome);
    printf("  Data Inicio: %02d/%02d/%04d\n", emprestimo->dataInicio.dia, emprestimo->dataInicio.mes, emprestimo->dataInicio.ano);
    printf("  Data Prevista: %02d/%02d/%04d\n", emprestimo->dataPrevista.dia, emprestimo->dataPrevista.mes, emprestimo->dataPrevista.ano);
    if  (emprestimo->devolvido) {
        printf("  Data Devolucao: %02d/%02d/%04d\n", emprestimo->dataDevolucao.dia, emprestimo->dataDevolucao.mes, emprestimo->dataDevolucao.ano);
    } else {
        printf("  Data Devolucao: Nao devolvido ainda\n");
    }
    printf("  Dias Atraso: %d\n", emprestimo->diasAtraso);
    printf("  Valor Cobranca: %.2f\n", emprestimo->valorCobranca);//verificar o que será
    return true;
}

void controlarEmprestimos(Emprestimo emprestimo){
    printf("Essa função ainda não foi feita.");
}

void gerarTabelaDisponibilidade(Brinquedo brinquedo){
    printf("Essa função ainda não foi feita.");
}