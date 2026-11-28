#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include "../headers/defs.h"
#include "../headers/continua.h"
#include "../headers/tabela_servs.h"

int main(int argc, char **argv) {
    // Verifica uso correto
    if(argc != 2) {
        fprintf(stderr, "Uso correto: %s <tabela_servs>\n", argv[0]);
        return ERROR;
    }

    continua_ini();
    define_nome_arq_tabela(argv[1]);

    while (mantem_ate_SIGINT()) {
        atualiza_total_conex();
        sleep(1);
    }
    return NOERROR;
}