#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "../headers/tabela_servs.h"

#define TAB_NUM_SERVS              48
#define TAB_TOTAL_CONEX            47
#define TAB_ID                      2
#define TAB_CONEX                   8
#define TAB_HOST                   19
#define TAB_PORTA                  37
#define TAB_STATUS                 45
#define TAB_TAM_LINHA              54
#define TAB_INI_DADOS               6

#define ERROR -1
#define NOERROR 0

/*
-----------------------------------------------------
| Número de servidores:                         000 |
| Total de conexões:                           0000 |
|---------------------------------------------------|
| ID  | Conexões | Host            | Porta | Status |
|---------------------------------------------------|
| 000 | 0000     | 111.111.111.111 | 00000 | DOWN   |
-----------------------------------------------------
*/

char *NOME_ARQ_TABELA;

/* FUNÇÕES INTERNAS */

void acha_linha(FILE *tabela, int id) {
    fseek(tabela, TAB_TAM_LINHA * (TAB_INI_DADOS + id - 1) + 3, SEEK_SET);
}

char *le_linha(FILE *tabela, int id) {
    char *linha = malloc(sizeof(char) * (TAB_TAM_LINHA + 1));
    if(linha == NULL){
        printf("Erro na alocacao linha (le_linha)\n");
        return NULL;
    }
    linha[TAB_TAM_LINHA] = '\0';

    acha_linha(tabela, id);
    fread(linha, sizeof(char), TAB_TAM_LINHA, tabela);
    return linha;
}

int pega_num(char *linha, int ini) {
    linha += ini;
    int num;
    char *fim = strchr(linha, ' ');
    fim[0] = '\0';
    num = atoi(linha);
    fim[0] = ' ';
    return num;
}

char *pega_string(char *linha, int ini) {
    linha += ini;
    char *fim = strchr(linha, ' ');
    fim[0] = '\0';
    char *result = malloc(TAB_TAM_LINHA * sizeof(char));
    if(result == NULL){
        printf("Erro na alocacao resulta (pega_string)\n");
        return NULL;
    }
    strcpy(result, linha);
    fim[0] = ' ';
    return result;
}

Status pega_status(char *linha) {
    if(strstr(linha, "UP"))
        return UP;
    return DOWN;
}

int get_quant_servs_interna(FILE *tabela) {
    int total;
    fseek(tabela, TAB_TAM_LINHA + TAB_NUM_SERVS, SEEK_SET);
    fscanf(tabela, "%d", &total);
    return total;
}

Serv_Dados get_dados_serv_interna(char *linha) {
    Serv_Dados sd;
    sd.id = pega_num(linha, TAB_ID);
    sd.conexoes = pega_num(linha, TAB_CONEX);
    sd.host = pega_string(linha, TAB_HOST);
    if(sd.host == NULL){
        printf("ERROR: sd.host = NULL");
    }
    sd.porta = pega_string(linha, TAB_PORTA);
    if(sd.porta == NULL){
        printf("ERROR: sd.porta = NULL");
    }
    sd.status = pega_status(linha);
    return sd;
}

/* FUNÇÕES EXTERNAS */

void define_nome_arq_tabela(char *nome) {
    NOME_ARQ_TABELA = nome;
}

int get_quant_servs() {
    FILE *tabela = fopen(NOME_ARQ_TABELA, "r+");
    if(tabela == NULL){ // verifica se abriu
        fprintf(stderr, "Erro ao abrir tabela de servidores: %s\n", NOME_ARQ_TABELA);
        return NOERROR;
    }
    int total = get_quant_servs_interna(tabela);
    fclose(tabela);
    return total;
}

int get_total_conexoes() {
    FILE *tabela = fopen(NOME_ARQ_TABELA, "r+");
    if(tabela == NULL){ // verifica se abriu
        fprintf(stderr, "Erro ao abrir tabela de servidores: %s\n", NOME_ARQ_TABELA);
        return NOERROR;
    }
    int total;
    fseek(tabela,  2 * TAB_TAM_LINHA + TAB_TOTAL_CONEX, SEEK_SET);
    fscanf(tabela, "%d", &total);
    fclose(tabela);
    return total;
}

int tem_servidores_ativos() {
    FILE *tabela = fopen(NOME_ARQ_TABELA, "r+");
    if(tabela == NULL){ // verifica se abriu
        fprintf(stderr, "Erro ao abrir tabela de servidores: %s\n", NOME_ARQ_TABELA);
        return NOERROR;
    }

    int n = get_quant_servs_interna(tabela);
    
    for(int i = 1; i <= n; i++) {
        char *linha = le_linha(tabela, i);
        if(pega_status(linha) == UP) {
            free(linha);
            fclose(tabela);
            return 1;
        }
        free(linha);
    }
    fclose(tabela);
    return 0;
}

Serv_Dados get_dados_serv(int id) {
    FILE *tabela = fopen(NOME_ARQ_TABELA, "r+");
    if(tabela == NULL){ // verifica se abriu
        fprintf(stderr, "Erro ao abrir tabela de servidores: %s\n", NOME_ARQ_TABELA);
        exit(1);
    }

    char *linha = le_linha(tabela, id);

    Serv_Dados sd = get_dados_serv_interna(linha);

    fclose(tabela);
    free(linha);
    return sd;
}

Serv_Dados melhor_serv(int (*comp)(Serv_Dados x1, Serv_Dados x2)) {
    FILE *tabela = fopen(NOME_ARQ_TABELA, "r+");
    if(tabela == NULL){ // verifica se abriu
        fprintf(stderr, "Erro ao abrir tabela de servidores: %s\n", NOME_ARQ_TABELA);
        exit (1);
    }

    char *linha = le_linha(tabela, 1);
    Serv_Dados melhor = get_dados_serv_interna(linha);

    int n = get_quant_servs_interna(tabela);

    for(int i = 2; i <= n; i++) {
        acha_linha(tabela, i);
        fread(linha, sizeof(char), TAB_TAM_LINHA, tabela);
        Serv_Dados item = get_dados_serv_interna(linha);
        if(comp(melhor, item) > 0){
            desaloca_dados(melhor);
            melhor = item;
        }
        else{
            desaloca_dados(item);
        }
    }

    free(linha);
    fclose(tabela);
    return melhor;
}

void status_serv_down(int id) {
    if(id <= 0){
        printf("id invalido (status_serv_down)\n");
        return;
    }

    FILE *tabela = fopen(NOME_ARQ_TABELA, "r+");
    if(tabela == NULL){ // verifica se abriu
        fprintf(stderr, "Erro ao abrir tabela de servidores: %s\n", NOME_ARQ_TABELA);
        return;
    }

    acha_linha(tabela, id);
    fseek(tabela, TAB_STATUS, SEEK_CUR);
    fprintf(tabela, "DOWN");

    fclose(tabela);
}

void status_serv_up(int id) {
    FILE *tabela = fopen(NOME_ARQ_TABELA, "r+");
    if(tabela == NULL){ // verifica se abriu
        fprintf(stderr, "Erro ao abrir tabela de servidores: %s\n", NOME_ARQ_TABELA);
        return;
    }

    acha_linha(tabela, id);
    fseek(tabela, TAB_STATUS, SEEK_CUR);
    fprintf(tabela, "UP  ");

    fclose(tabela);
}

void flip_status_serv(int id) {
    FILE *tabela = fopen(NOME_ARQ_TABELA, "r+");
    if(tabela == NULL){ // verifica se abriu
        fprintf(stderr, "Erro ao abrir tabela de servidores: %s\n", NOME_ARQ_TABELA);
        return;
    }
    char *linha = le_linha(tabela, id);
    Status status = pega_status(linha);

    acha_linha(tabela, id);
    fseek(tabela, TAB_STATUS, SEEK_CUR);
    
    if(status == UP)
        fprintf(tabela, "DOWN");
    else
        fprintf(tabela, "UP  ");
    fclose(tabela);
    free(linha);
}

void incrementa_conexoes(int id) {
    FILE *tabela = fopen(NOME_ARQ_TABELA, "r+");
    if(tabela == NULL){ // verifica se abriu
        fprintf(stderr, "Erro ao abrir tabela de servidores: %s\n", NOME_ARQ_TABELA);
        return;
    }
    char *linha = le_linha(tabela, id);
    int conex = pega_num(linha, TAB_CONEX);

    acha_linha(tabela, id);
    fseek(tabela, TAB_CONEX, SEEK_CUR);
    conex++;
    fprintf(tabela, "%04d", conex);
    fclose(tabela);
    free(linha);
}

void decrementa_conexoes(int id) {
    FILE *tabela = fopen(NOME_ARQ_TABELA, "r+");
    if(tabela == NULL){ // verifica se abriu
        fprintf(stderr, "Erro ao abrir tabela de servidores: %s\n", NOME_ARQ_TABELA);
        return;
    }
    char *linha = le_linha(tabela, id);
    int conex = pega_num(linha, TAB_CONEX);

    acha_linha(tabela, id);
    fseek(tabela, TAB_CONEX, SEEK_CUR);
    conex--;
    fprintf(tabela, "%04d", conex);
    fclose(tabela);
    free(linha);    // libera linha
}

void reseta_conexoes(int id) {
    FILE *tabela = fopen(NOME_ARQ_TABELA, "r+");
    if(tabela == NULL){ // verifica se abriu
        fprintf(stderr, "Erro ao abrir tabela de servidores: %s\n", NOME_ARQ_TABELA);
        return;
    }
    acha_linha(tabela, id);
    fseek(tabela, TAB_CONEX, SEEK_CUR);
    fprintf(tabela, "0000");
    fclose(tabela);
}

void desaloca_dado(Serv_Dados sd) {
    free(sd.host);
    free(sd.porta);
}

#define LINHA_HORIZONTAL   "-----------------------------------------------------\n"
#define CAMPO_NUM_SERVS    "| Número de servidores:                         "
#define LINHA_QUANT_CONECT "| Total de conexões:                           0000 |\n"
#define CABECALHO          "| ID  | Conexões | Host            | Porta | Status |\n"
void gera_tabela_servs(int n, int porta) {
/*
-----------------------------------------------------
| Número de servidores:                         000 |
| Total de conexões:                           0000 |
|---------------------------------------------------|
| ID  | Conexões | Host            | Porta | Status |
|---------------------------------------------------|
| 000 | 0000     | 111.111.111.111 | 00000 | DOWN   |
-----------------------------------------------------
*/
    FILE *saida = fopen(NOME_ARQ_TABELA, "w");
    if(saida == NULL){  // verifica se abriu
        fprintf(stderr, "Erro ao abrir o arquivo: %s\n", NOME_ARQ_TABELA);
        return;
    }

    fprintf(saida, LINHA_HORIZONTAL);
    fprintf(saida, CAMPO_NUM_SERVS);
    fprintf(saida, "%3d |\n", n);
    fprintf(saida, LINHA_QUANT_CONECT);
    fprintf(saida, LINHA_HORIZONTAL);
    fprintf(saida, CABECALHO);
    fprintf(saida, LINHA_HORIZONTAL);

    for(int i = 1; i <= n; i++) {
        fprintf(saida, "| %03d | 0000     | 127.0.1.1       | %05d | DOWN   |\n",
                           i,                             i + porta);
    }
    
    fprintf(saida, LINHA_HORIZONTAL);
    fclose(saida);
}
