
#include <stdio.h>

#include <stdlib.h>

#include <unistd.h>
 
int main(int argc, char *argv[]) {

    printf("=== Parallel File Processing & Benchmarking ===\n");

    printf("Projet Systèmes d'Exploitation Avancé 1\n\n");
 
    printf("Nombre d'arguments: %d\n", argc);
 
    for (int i = 0; i < argc; i++) {

        printf("argv[%d] = %s\n", i, argv[i]);

    }
 
    printf("\nTest environnement Linux:\n");

    printf("PID du processus courant: %d\n", getpid());
 
    return 0;

}

