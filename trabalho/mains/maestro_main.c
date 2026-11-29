#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <time.h>
#include "../headers/continua.h"
#include "../headers/tabela_servs.h"

#define NOME_EXEC_SERV "./servidor"
#define NOME_EXEC_CLI  "./cliente"
#define NOME_EXEC_LB  "./lb"
#define NOME_EXEC_MON "./monitor"

int num_servs = 1;
int num_clis  = 1;
int round_robin = 0;
int proc_atual = 0;
char *nome_tab;
int *procs_criados;

void imprime_inicio() {
    printf("Digite um número entre 1 e %d e aperte enter para derrubar o servidor correspondente\n", num_servs);
    printf("Insira o número novamente para recuperá-lo\n");
    printf("Para parar a execução, digite Ctrl + C\n");
}

void registra_opts(int argc, char **argv) {
    int opt = getopt(argc, argv, "s:c:rt:");
    while(opt > 0) {
        switch (opt) {
        case 's':
            num_servs = atoi(optarg);
            break;
        case 'c':
            num_clis = atoi(optarg);
            break;
        case 'r':
            round_robin = 1;
            break;
        case 't':
            strcpy(nome_tab, optarg);
            break;
        default:
            break;
        }
        opt = getopt(argc, argv, "s:c:rt:");
    }
    if(strlen(nome_tab) == 0) {
        printf("necessário passar nome para tabela com -t\n");
        exit(1);
    }
}

void cria_processo(char *comando, char **co_args, int pos) {
    if(pos >= 0) {
        procs_criados[pos] = fork();
        if(procs_criados[pos] == 0) {
            co_args[2] = troca_porta(atoi(co_args[1]));
            execv(comando, co_args);
            exit(0);
        }
    }
    else {
        procs_criados[proc_atual] = fork();
        if(procs_criados[proc_atual] == 0) {
            execv(comando, co_args);
            exit(0);
        }
        proc_atual++;
    }
}

void cria_servidor(int i, int pos) {
    Serv_Dados sd = get_dados_serv(i);

    char **args = malloc(5 * sizeof(char *));
    args[0] = NOME_EXEC_SERV;
    args[1] = malloc(50);
    args[2] = sd.porta;
    args[3] = nome_tab;
    args[4] = NULL;

    sprintf(args[1], "%d", i);

    cria_processo(NOME_EXEC_SERV, args, pos);
    desaloca_dado(sd);
    free(args[1]);
    free(args);
}

void cria_cliente(int i, int lb_porta) {
    char **args = malloc(4 * sizeof(char *));
    args[0] = NOME_EXEC_CLI;
    args[1] = malloc(50);
    args[2] = malloc(50);
    args[3] = NULL;

    sprintf(args[1], "%d", i);
    sprintf(args[2], "%d", lb_porta);

    cria_processo(NOME_EXEC_CLI, args, -1);
    free(args[1]);
    free(args[2]);
    free(args);
}

void cria_lb(int lb_porta) {
    char **args = malloc(5 * sizeof(char *));
    args[0] = NOME_EXEC_LB;
    args[1] = nome_tab;
    args[3] = malloc(50);
    args[4] = NULL;

    if(round_robin)
        args[2] = "RR";
    else
        args[2] = "LC";

    sprintf(args[3], "%d", lb_porta);
    cria_processo(NOME_EXEC_LB, args, -1);
    free(args[3]);
    free(args);
}

void cria_monitor() {
    char **args = malloc(3 * sizeof(char *));
    args[0] = NOME_EXEC_MON;
    args[1] = nome_tab;
    args[2] = NULL;

    cria_processo(NOME_EXEC_MON, args, -1);
    free(args);
}

int main(int argc, char **argv) {
    continua_ini();
    nome_tab = malloc(32);
    nome_tab[0] = 0;

    registra_opts(argc, argv);
    define_nome_arq_tabela(nome_tab);

    srand(time(NULL));
    int lb_porta = (rand() % 100) * 10 + 8000;

    gera_tabela_servs(num_servs, lb_porta);

    procs_criados = malloc(sizeof(int) * (num_servs + num_clis + 5));

    system("clear");
    
    for(int i = 1; i <= num_servs; i++)
        cria_servidor(i, -1);

    sleep(1);

    cria_lb(lb_porta);
    
    sleep(1);
    for(int i = 1; i <= num_clis; i++)
        cria_cliente(i, lb_porta);

    cria_monitor();

    imprime_inicio();

    while(mantem_ate_SIGINT()) {
        int d;
        scanf("%d", &d);
        d--;
        if(d >= 0 && d < num_servs) {
            if(procs_criados[d] == -1) {
                cria_servidor(d + 1, d);
                printf("Recuperando Servidor %d\n", d + 1);
            }
            else {
                kill(procs_criados[d], SIGINT);
                procs_criados[d] = -1;
                printf("Derrubando Servidor %d\n", d + 1);
            }
        }
        else 
            printf("Comando inválido.\n");
    }

    for(int i = 0; i < proc_atual; i++) {
        if(procs_criados[i] > 0) 
            kill(procs_criados[i], SIGINT);
    }
    
    return 0;
}