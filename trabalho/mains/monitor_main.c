#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include "../headers/defs.h"
#include "../headers/continua.h"
#include "../headers/cliente.h"
#include "../headers/tabela_servs.h"

#define NOME_MONITOR "Monitor"

int main(int argc, char **argv) {
    // Verifica uso correto
    if(argc != 2) {
        fprintf(stderr, "Uso correto: %s <tabela_servs>\n", argv[0]);
        return ERROR;
    }

    continua_ini();

    cli_define_nome(NOME_MONITOR);
    define_nome_arq_tabela(argv[1]);
    int num_servs = get_quant_servs();
    char *resposta = malloc(sizeof(char) * TAM_MAX);

    Serv_Dados sd;

    int garfo = fork();
    if(garfo < 0) {
        fprintf(stderr, "erro fork\n");
        exit(1);
    }
    if(garfo == 0) {
        while (mantem_ate_SIGINT()) 
            atualiza_total_conex();
        exit(0);
    }

    while (mantem_ate_SIGINT()) {

        for(int i = 1; i <= num_servs; i++) {
            sd = get_dados_serv(i);

            if(cli_cria_conexao(sd.host, sd.porta) == ERROR ||
               cli_envia_mensagem(NOME_MONITOR, resposta) == ERROR) {
                fprintf(stderr, "[%s] [Servidor %d] DOWN\n", NOME_MONITOR, i);
            }
            else if(sd.status == DOWN) {
                status_serv_up(i);
                fprintf(stderr, "[%s] [Servidor %d] UP\n", NOME_MONITOR, i);
            }

            cli_encerra_conexao();
        }
        
        sleep(1);
    }
    free(resposta);

    return NOERROR;
}