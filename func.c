#include "func.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

static int calcularDiasAtraso(Data dataDevolucao, Data dataPrevista);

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
        int situacao;
        int lidos=sscanf(linha, "%d;%d;%49[^;];%199[^;];%74[^;];%49[^;];%d",
                         &b.id,&b.idUsuario,b.nome,b.descricao,b.foto,b.condicao,&situacao);
        if(lidos!=7){
            continue;
        }
        b.situacao = situacao != 0;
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
        int lidos=sscanf(linha, "%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%lf;%74[^;];%d",
                         &p.id,&p.idBrinquedo,&p.idInteressado,&p.idPertencente,&p.dataInicio.dia,&p.dataInicio.mes,&p.dataInicio.ano,&p.dataPrevista.dia,&p.dataPrevista.mes,&p.dataPrevista.ano,&p.valorProposto,p.local,&p.status);
        if(lidos!=13){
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

    fprintf(f, "id;idBrinquedo;idInteressado;idPertencente;diaInicio;mesInicio;anoInicio;diaPrevista;mesPrevista;anoPrevista;valorProposto;local;status\n");
    const Proposta *v=l->dados;
    for(int i=0;i<l->quantidade;i++){
        fprintf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%.2f;%s;%d\n",
                 v[i].id, v[i].idBrinquedo, v[i].idInteressado, v[i].idPertencente, v[i].dataInicio.dia,
                 v[i].dataInicio.mes, v[i].dataInicio.ano, v[i].dataPrevista.dia,
                 v[i].dataPrevista.mes, v[i].dataPrevista.ano, v[i].valorProposto, v[i].local,v[i].status);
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
    Usuario *U = usuarios->dados;
    for (int i = 0; i < usuarios->quantidade; i++) {
        if (strcmp(U[i].nomeUsuario, nome) == 0) {
            return &U[i];
        }
    }
    return NULL;
}

Usuario *buscarUsuarioPorId(const Lista *usuarios, int id) {
    Usuario *U = usuarios->dados;
    int i;
    for (i = 0; i < usuarios->quantidade; i++) {
        if (U[i].id == id) {
            return &U[i];
        }
    }
    return NULL;
}

Brinquedo *buscarBrinquedoPorId(const Lista *brinquedos, int id) {
    Brinquedo *B = brinquedos->dados;
    int i;
    for (i = 0; i < brinquedos->quantidade; i++) {
        if (B[i].id == id) {
            return &B[i];
        }
    }
    return NULL;
}

Proposta *buscarPropostaPorId(const Lista *propostas, int id) {
    Proposta *P = propostas->dados;
    int i;
    for (i = 0; i < propostas->quantidade; i++) {
        if (P[i].id == id) {
            return &P[i];
        }
    }
    return NULL;
}

Emprestimo *buscarEmprestimoPorId(const Lista *emprestimos, int id) {
    Emprestimo *E = emprestimos->dados;
    int i;
    for (i = 0; i < emprestimos->quantidade; i++) {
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

    int tentativa;
    for (tentativa = 1; tentativa <= 3; tentativa++) {
        lerTexto("Senha: ", senha, sizeof(senha));
        if (strcmp(senha, u->senha) == 0) {
            *ativo = *u;
            return true;
        }
        printf("Senha incorreta! (%d de 3)\n", tentativa);
    }
    printf("Numero maximo de tentativas atingido. Login falhou.\n");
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
    novo.situacao = true; // Disponível por padrão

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
    printf("Deseja ver todos os brinquedos? ou somente os disponiveis? ou somente os indisponiveis?(digite 0 para todos, 1 para disponiveis, 2 para indisponiveis): ");
    int opcao, i;
    scanf("%d", &opcao);
    printf("Lista de Brinquedos\n");
    printf("--------------------------------------\n");
    if (opcao == 0){
        for(i=0; i<brinquedos->quantidade; i++){
            brinquedo = dados[i];  
            printf("[%d] %s - %s\n", brinquedo.id, brinquedo.nome, brinquedo.situacao ? "Disponivel" : "Indisponivel");
        }
    } else if (opcao == 1){
        for (i=0; i<brinquedos->quantidade; i++){
            brinquedo = dados[i];
            if (brinquedo.situacao == true){
                printf("[%d] %s - Disponivel\n", brinquedo.id, brinquedo.nome);
            }
        }
    } else if (opcao == 2){
        for (i=0; i<brinquedos->quantidade; i++){
            brinquedo = dados[i];
            if (brinquedo.situacao == false){
                printf("[%d] %s - Indisponivel\n", brinquedo.id, brinquedo.nome);
            }
        }
    } else {
        printf("Opcao invalida!\n");
    }
    printf("--------------------------------------\n");
}

void exibirbrinquedospornome(Lista *brinquedos) {
    char resposta[4]; 
    fgets(resposta, sizeof(resposta), stdin);
    if (!lerTexto("Deseja ver os brinquedos com determinado nome?[S/N]: ", resposta, sizeof(resposta))) {
        printf("Entrada invalida!\n");
        return;
    }
    if (strcmp(resposta, "N") == 0 || strcmp(resposta, "n") == 0) {
        return;
    }
    else if (strcmp(resposta, "S") == 0 || strcmp(resposta, "s") == 0) {
        char nome[50];
        if (!lerTexto("Digite o nome do brinquedo que deseja buscar: ", nome, sizeof(nome))) {
            printf("Entrada invalida!\n");
            return;
        }
        Brinquedo *dados = brinquedos->dados;
        for (int i = 0; i < brinquedos->quantidade; i++) {
            Brinquedo brinquedo = dados[i];
            if (strcmp(brinquedo.nome, nome) == 0) {
                printf("[%d] %s - %s\n", brinquedo.id, brinquedo.nome, brinquedo.situacao ? "Disponivel" : "Indisponivel");
            }
        }
    }
}

bool verDetalhesBrinquedo(Lista *brinquedos, Lista *usuarios){//pode-se transdormar em loop para ver detalhes de varios brinquedos, mas por enquanto vai ser apenas um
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

    // busca o usuario pelo id
    Usuario *usuarioPertencente = buscarUsuarioPorId(usuarios, brinquedo->idUsuario);
    if (usuarioPertencente == NULL) {
        printf("Usuário nao encontrado.\n");
        return false;
    }
    
    // exibe as informações
    printf("--------------------------------------\n");
    printf("Id: %d\n", brinquedo->id);
    printf("Ofertante: %s\n", usuarioPertencente->nomeUsuario);
    printf("Nome: %s\n", brinquedo->nome);
    printf("Descricao: %s\n", brinquedo->descricao);
    printf("Condicao: %s\n", brinquedo->condicao);
    printf("Foto: %s\n", brinquedo->foto);
    return true;
}

void manifestarInteresse(Lista *propostas, Lista *brinquedos, Usuario ativo) {
    char escolha[2];
    printf("--------------------------------------\n");
    if(!lerTexto("Deseja manifestar interesse nesse brinquedo [S/N]: ", escolha, sizeof(escolha))) {
        return;
    }
    
    if(strcmp(escolha, "S") == 0 || strcmp(escolha, "s") == 0) {
        fazerNegociacao(propostas, brinquedos, ativo);
    }
}

bool fazerNegociacao(Lista *propostas, Lista *brinquedos, Usuario ativo) {
    Proposta nova = {0};
    printf("Para fazer proposta, favor informe;\n");

    char id[10], diaInicio[10], mesInicio[10], anoInicio[10], diaPrevista[10], mesPrevista[10], anoPrevista[10], valorProposto[20];
    
    if (!lerTexto("Id do brinquedo: ", id, sizeof(id)) ||
        !lerTexto("Data de inicio dia: ", diaInicio, sizeof(diaInicio)) || 
        !lerTexto("Data de inicio mes: ", mesInicio, sizeof(mesInicio)) ||
        !lerTexto("Data de inicio ano: ", anoInicio, sizeof(anoInicio)) ||
        !lerTexto("Data prevista para devolucao dia: ", diaPrevista, sizeof(diaPrevista)) || 
        !lerTexto("Data prevista para devolucao mes: ", mesPrevista, sizeof(mesPrevista)) ||
        !lerTexto("Data prevista para devolucao ano: ", anoPrevista, sizeof(anoPrevista)) ||
        !lerTexto("Valor proposto(0 para doacao): ", valorProposto, sizeof(valorProposto)) ||
        !lerTexto("Local troca: ", nova.local, sizeof(nova.local))){
        return false;
    }

    // busca pelo id o brinquedo
    Brinquedo *brinquedo = buscarBrinquedoPorId(brinquedos, atoi(id));
    if (brinquedo == NULL) {
        printf("Brinquedo nao encontrado.\n");
        return false;
    }

    
    nova.id = proximoId(propostas);
    nova.idBrinquedo = (int) strtol(id, NULL, 10);
    nova.idInteressado = ativo.id;
    nova.idPertencente = brinquedo->idUsuario;
    nova.dataInicio.dia = (int) strtol(diaInicio, NULL, 10);
    nova.dataInicio.mes = (int) strtol(mesInicio, NULL, 10);
    nova.dataInicio.ano = (int) strtol(anoInicio, NULL, 10);
    nova.dataPrevista.dia = (int) strtol(diaPrevista, NULL, 10);
    nova.dataPrevista.mes = (int) strtol(mesPrevista, NULL, 10);
    nova.dataPrevista.ano = (int) strtol(anoPrevista, NULL, 10);
    nova.valorProposto = (double) strtod(valorProposto, NULL);
    nova.status = PENDENTE;

    if (!adicionarItem(propostas, &nova)) {
        printf("Erro de memoria!\n");
        return false;
    }

    printf("Negociacao realizada com sucesso! Favor aguardar a resposta do proprietario.\n");
    return true;
}

bool verPropostasUsuario(Lista *propostas, Lista *brinquedos, Lista *usuarios, Usuario ativo){
    Proposta *v = propostas->dados;
    Proposta proposta;
    bool temPropostas = false;

    for (int i = 0; i < propostas->quantidade; i++) {
        proposta = v[i];
        if (proposta.idInteressado == ativo.id && proposta.status == 0) {
            // busca pelo id o brinquedo
            Brinquedo *brinquedo = buscarBrinquedoPorId(brinquedos, proposta.idBrinquedo);
            if (brinquedo == NULL) {
                printf("Brinquedo nao encontrado.\n");
                return false;
            }
            
            // busca o usuario pelo id
            Usuario *dono = buscarUsuarioPorId(usuarios, brinquedo->idUsuario);
            if (dono == NULL) {
                printf("Usuário dono nao encontrado.\n");
                return false;
            }

            printf("Id: %d\n", proposta.id);
            printf("Brinquedo: %s\n", brinquedo->nome);
            printf("Dono: %s\n", dono->nomeUsuario);
            printf("Data de inicio: %d/%d/%d\n", proposta.dataInicio.dia, proposta.dataInicio.mes, proposta.dataInicio.ano);
            printf("Data de prevista para devolucao: %d/%d/%d\n", proposta.dataPrevista.dia, proposta.dataPrevista.mes, proposta.dataPrevista.ano);
            if (proposta.valorProposto > 0) {
                printf("Valor proposto: %.2f\n", proposta.valorProposto);
            }
            else {
                printf("Doacao\n");
            }
            printf("Local: %s\n", proposta.local);
            printf("--------------------------------------\n");
            if (proposta.idInteressado == ativo.id) {
                temPropostas = true;
            }
        }
        else if (proposta.idPertencente == ativo.id && proposta.status == 0) {
            // busca pelo id o brinquedo
            Brinquedo *brinquedo = buscarBrinquedoPorId(brinquedos, proposta.idBrinquedo);
            if (brinquedo == NULL) {
                printf("Brinquedo nao encontrado.\n");
                return false;
            }

            // busca o usuario pelo id
            Usuario *interessado = buscarUsuarioPorId(usuarios, proposta.idInteressado);
            if (interessado == NULL) {
                printf("Usuário interessado nao encontrado.\n");
                return false;
            }

            printf("Id: %d\n", proposta.id);
            printf("Brinquedo: %s\n", brinquedo->nome);
            printf("Interessado: %s\n", interessado->nomeUsuario);
            printf("Data de inicio: %d/%d/%d\n", proposta.dataInicio.dia, proposta.dataInicio.mes, proposta.dataInicio.ano);
            printf("Data de prevista para devolucao: %d/%d/%d\n", proposta.dataPrevista.dia, proposta.dataPrevista.mes, proposta.dataPrevista.ano);
            if (proposta.valorProposto > 0) {
                printf("Valor proposto: %.2f\n", proposta.valorProposto);
            }
            else {
                printf("Doacao\n");
            }
            printf("Local: %s\n", proposta.local);
            printf("--------------------------------------\n");
            if (proposta.idPertencente == ativo.id) {
                temPropostas = true;
            }
        }

    }
    if(!temPropostas){
        printf("NENHUMA PROPOSTA PENDENTE.\n");
        return false;
    }
    return true;
}

bool gerenciarPropostas(Lista *propostas, Lista *emprestimos, Usuario ativo){
    char id_proposta_busca[10];
    char decisao[10];
    
    if(!lerTexto("Qual proposta voce deseja responder (digite o id): ", id_proposta_busca, sizeof(id_proposta_busca))){
        return false;
    }
    
    // busca a proposta pelo id
    Proposta *proposta = buscarPropostaPorId(propostas, atoi(id_proposta_busca));
    if (proposta == NULL) {
        printf("Proposta nao encontrado.\n");
        return false;
    }
    if(proposta->idPertencente != ativo.id){
        printf("Voce nao tem permissao para gerenciar essa proposta.\n");
        return false;
    }
    
    if(!lerTexto("Aceitar proposta [S/N]? ", decisao, sizeof(decisao))){
        return false;
    }

    if(strcmp(decisao, "S")==0){
        Emprestimo novo = {0};
        proposta->status = ACEITA;
        novo.id = proximoId(emprestimos);
        novo.idProposta = proposta->id;
        novo.dataInicio = proposta->dataInicio;
        novo.dataPrevista = proposta->dataPrevista;
        novo.dataDevolucao.dia = 0;
        novo.dataDevolucao.mes = 0;
        novo.dataDevolucao.ano = 0;
        novo.devolvido = false;
        novo.diasAtraso = 0;
        novo.valorCobranca = proposta->valorProposto;

        if (!adicionarItem(emprestimos, &novo)) {
            printf("Erro de memoria!\n");
            return false;
        }
    }else if(strcmp(decisao, "N")==0){
        printf("Deseja fazer contra-proposta? (S/N): ");
        if(!lerTexto("", decisao, sizeof(decisao))){
            return false;
        }

        if(strcmp(decisao, "N")==0){
        proposta->status = RECUSADA;
        return false;
        }

        else if(strcmp(decisao, "S")==0){
            printf("informe os novos dados da proposta:\n");
            Proposta nova = {0};
            char diaInicio[10], mesInicio[10], anoInicio[10], diaPrevista[10], mesPrevista[10], anoPrevista[10], valorProposto[20];
            if (!lerTexto("Data de inicio dia: ", diaInicio, sizeof(diaInicio)) || 
                !lerTexto("Data de inicio mes: ", mesInicio, sizeof(mesInicio)) ||
                !lerTexto("Data de inicio ano: ", anoInicio, sizeof(anoInicio)) ||
                !lerTexto("Data prevista para devolucao dia: ", diaPrevista, sizeof(diaPrevista)) || 
                !lerTexto("Data prevista para devolucao mes: ", mesPrevista, sizeof(mesPrevista)) ||
                !lerTexto("Data prevista para devolucao ano: ", anoPrevista, sizeof(anoPrevista)) ||
                !lerTexto("Valor proposto(0 para doacao): ", valorProposto, sizeof(valorProposto)) ||
                !lerTexto("Local troca: ", nova.local, sizeof(nova.local))){
                return false;
            }

            proposta->dataInicio.dia = (int) strtol(diaInicio, NULL, 10);
            proposta->dataInicio.mes = (int) strtol(mesInicio, NULL, 10);
            proposta->dataInicio.ano = (int) strtol(anoInicio, NULL, 10);
            proposta->dataPrevista.dia = (int) strtol(diaPrevista, NULL, 10);
            proposta->dataPrevista.mes = (int) strtol(mesPrevista, NULL, 10);
            proposta->dataPrevista.ano = (int) strtol(anoPrevista, NULL, 10);
            proposta->valorProposto = (double) strtod(valorProposto, NULL);
        }
    }
    return true;
}

bool verEmprestimosporUsuario(Lista *propostas, Lista *brinquedos, Lista *emprestimos, Usuario ativo){
    bool temEmprestimosAtivo = false;
    Emprestimo *dados = emprestimos->dados;
    if (dados == NULL || emprestimos->quantidade == 0) {
        printf("Nenhum emprestimo encontrado.\n");
        return false;
    }
    Emprestimo emprestimo;
    printf("Lista de Emprestimos Ativos\n");
    printf("--------------------------------------\n");
    for(int i=0; i<emprestimos->quantidade; i++){
        emprestimo = dados[i];
        Proposta *proposta = buscarPropostaPorId(propostas, emprestimo.idProposta);
        if (proposta == NULL) {
            printf("Proposta nao encontrada para o emprestimo com id: %d\n", emprestimo.id);
            continue;
        }

        if(ativo.id == proposta->idPertencente && emprestimo.devolvido == 0){
            Brinquedo *brinquedo = buscarBrinquedoPorId(brinquedos, proposta->idBrinquedo);
            if (brinquedo == NULL) {
                printf("Brinquedo nao encontrado para o emprestimo com id: %d\n", emprestimo.id);
                continue;
            }
            printf("[%d] %s\n", emprestimo.id ,brinquedo->nome);//nome brinquedo
            temEmprestimosAtivo = true;
        }
    }
    
    if(!temEmprestimosAtivo){
        printf("Nenhum emprestimo ativo.\n");
        return false;
    }
    
    char entrada[10];
    lerTexto("Deseja finalizar algum emprestimo? (S/N): ", entrada, sizeof(entrada));
    if(strcmp(entrada, "N") == 0 || strcmp(entrada, "n") == 0){
        return false;
    }
    
    printf("--------------------------------------\n");
    
    return true;
}

bool finalizarEmprestimo(Lista *emprestimos, float preco_atraso){
    char id_emprestimo_busca[10];

    if(!lerTexto("Qual emprestimo voce deseja finaliza: ", id_emprestimo_busca, sizeof(id_emprestimo_busca))){
        printf("Erro ao ler texto.\n");
        return false;
    }

    Emprestimo *emprestimo = buscarEmprestimoPorId(emprestimos, atoi(id_emprestimo_busca));
    if (emprestimo == NULL) {
        printf("Emprestimo nao encontrado.\n");
        return false;
    }

    char dia[10], mes[10], ano[10];
    if(!lerTexto("Digite a data de devolucao (dia): ", dia, sizeof(dia)) ||
       !lerTexto("Digite a data de devolucao (mes): ", mes, sizeof(mes)) ||
       !lerTexto("Digite a data de devolucao (ano): ", ano, sizeof(ano))){
        printf("Erro ao ler texto.\n");
        return false;
    }

    emprestimo->dataDevolucao.dia = (int) strtol(dia, NULL, 10);
    emprestimo->dataDevolucao.mes = (int) strtol(mes, NULL, 10);
    emprestimo->dataDevolucao.ano = (int) strtol(ano, NULL, 10);
    emprestimo->devolvido = true;
    emprestimo->diasAtraso = calcularDiasAtraso(emprestimo->dataDevolucao, emprestimo->dataPrevista);
    emprestimo->valorCobranca += emprestimo->diasAtraso * preco_atraso; // Exemplo de cálculo, pode ser ajustado conforme a regra de negócio
    return true;
}

int ehBissexto(int ano) {
    return (ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0);
}
long converterParaDias(Data d) {
    int diasMes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    long totalDias = 0;

    // 1. Soma os dias de todos os anos até 2025
    int a;
    for (a = 2025; a < d.ano; a++) {
        totalDias += ehBissexto(a) ? 366 : 365;
    }

    // 2. Soma os dias dos meses completos do ano atual
    for (int m = 0; m < d.mes - 1; m++) {
        totalDias += diasMes[m];
    }

    // Adiciona 1 dia se o ano atual for bissexto e já passou de fevereiro
    if (d.mes > 2 && ehBissexto(d.ano)) {
        totalDias += 1;
    }

    // 3. Soma os dias do mês atual
    totalDias += d.dia;

    return totalDias;
}

static int calcularDiasAtraso(Data dataDevolucao, Data dataPrevista) {
    long diasDevolucao = converterParaDias(dataDevolucao);
    long diasPrevista = converterParaDias(dataPrevista);
    return (int)(diasDevolucao - diasPrevista);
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
    char *dias[7]={"Segunda","Terca","Quarta","Quinta","Sexta","Sabado","Domingo"};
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