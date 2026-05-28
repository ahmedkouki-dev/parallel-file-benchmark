
#include <stdio.h>

#include <unistd.h>

#include "config.h"
 
int main(int argc, char *argv[]) {

    Config config;
 
    printf("=== Parallel File Processing & Benchmarking ===\n");

    printf("Projet Systèmes d'Exploitation Avancé 1\n\n");
 
    int parse_result = config_parse(&config, argc, argv);
 
    if (parse_result == 1) {

        return 0;

    }
 
    if (parse_result == -1) {

        return 1;

    }
 
    config_print(&config);
 
    printf("\nTest environnement Linux:\n");

    printf("PID du processus courant: %d\n", getpid());
 
    return 0;

}

