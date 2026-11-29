#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "../headers/cliente.h"      //Para se comunicar com os servidores
#include "../headers/continua.h"
#include "../headers/defs.h"
#include "../headers/servidor.h"     //Para se comunicar com os clientes
#include "../headers/tabela_servs.h"
#include "../headers/lb.h"

#define NOME_LB "Load Balancer"

int (*COMPARACAO_SERVS)(Serv_Dados x1, Serv_Dados x2);
Politica pl;

int serv_continua() {
    return mantem_ate_SIGINT();
}

int serv_mantem_conexao(char *mensagem) {
    return 0;
}

void serv_inicia_conexao() {

}

void serv_finaliza_conexao() {
    
}

void serv_trata_mensagem(char *mensagem) {
    if(mensagem == NULL || strlen(mensagem) == 0)
        return;

    /*
     Nessa função:
     * Escolhe-se um servidor com as funções do tabela_servs.h
     * Comunica-se com o servidor com as funções do cliente.h
     * (iniciar e encerrar a conexão)
     * Enviar o retorno para o cliente com a função serv_responde
    */

    // Verificar se tem servidores ativos antes de escolher 
    if(tem_servidores_ativos() == 0) return;

    Serv_Dados sd;

    char *resposta = malloc(sizeof(char) * TAM_MAX);
    if(resposta == NULL){
        printf("Erro na alocação 'resposta'\n");
        return;
    }

    do {
        // Escolhendo o servidor com base na politica
        if(pl == LC)
            sd = melhor_serv(seleciona_LC);
        else 
            sd = get_dados_serv(get_set_ultimo_serv());

        if(sd.id < 0) break;

        fprintf(stderr, "    [%s] Enviando mensagem [%s] para [Servidor %d]\n", NOME_LB, mensagem, sd.id);

        // ## Refazer o loop ou encerrar a funcao
        if(cli_cria_conexao(sd.host, sd.porta) == ERROR) break;

        if(cli_envia_mensagem(mensagem, resposta) == ERROR) break;
        
        cli_encerra_conexao();

        // Caso o servidor nao responder
        if(strlen(resposta) == 0)
            status_serv_down(sd.id);
            
    } while(strlen(resposta) == 0 && mantem_ate_SIGINT() && tem_servidores_ativos());
    
    // Verificar se tem servidores ativos antes de responder 
    if(tem_servidores_ativos() == 0) return;

    // achou o servidor
    serv_responde(resposta);   

    free(resposta);
}

int main(int argc, char *argv[]) {
    // Verifica uso correto
    if(argc != 4) {
        fprintf(stderr, "Uso correto: %s <nome_tabela_servs> <tipo_politica> <porta>\n", argv[0]);
        return ERROR;
    } 

    // Inicializa variáveis para poder usar
    // mantem_ate_SIGINT, que permite encerrar graciosamente com ^C
    continua_ini();

    // Definem nomes para impressão no log
    cli_define_nome(NOME_LB);
    serv_define_nome(NOME_LB);

    // Define o nome do arquivo que será usado pelo tabela servs
    define_nome_arq_tabela(argv[1]);

    // Escolher funcao de comparacao de servs
    pl = define_politica(argv[2]);
    if(pl == PL_INVALIDA) {
        fprintf(stderr, "Uso correto: %s <nome_tabela_servs> tipo <porta>\n", argv[0]);
        return ERROR;
    }

    return serv_escuta(argv[3]);
}
