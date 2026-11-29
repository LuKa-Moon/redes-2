#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include <limits.h>

#include "../headers/tabela_servs.h"
#include "../headers/lb.h"

Politica define_politica(const char *tipo){
    if(strcmp(tipo, "RR") == 0){
        printf("Politica definida como ROUND_ROBIN\n");
        return RR;
    } else if(strcmp(tipo, "LC") == 0){
        printf("Politica definida como LEAST_CONNECTIONS\n");
        return LC;
    } else {
        fprintf(stderr, "Politica desconhecida: %s\n", tipo);
        return PL_INVALIDA; // Valor padrão
    }
}

int seleciona_LC(Serv_Dados x1, Serv_Dados x2){
    if(x1.status == DOWN)
        return 1;
    if(x2.status == DOWN)
        return -1;
    if(x1.conexoes >= x2.conexoes)
        return 1;
    return -1;
}