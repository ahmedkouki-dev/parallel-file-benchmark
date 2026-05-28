
#include <stdio.h>

#include <string.h>

#include <unistd.h>
 
#include "config.h"

#include "file_processor.h"

#include "benchmark.h"

#include "process_mode.h"

#include "shared_memory_mode.h"

#include "message_queue_mode.h"

#include "thread_mode.h"

#include "hybrid_mode.h"

#include "exec_mode.h"

#include "barber_mode.h"
 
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
 
    FileStats stats;

    double start_time;

    double end_time;
 
    if (strcmp(config.mode, "sequential") == 0) {

        printf("\nMode choisi: traitement séquentiel\n");
 
        start_time = get_time_ms();
 
        if (process_file_sequential(config.input_file, &stats) != 0) {

            return 1;

        }
 
        end_time = get_time_ms();
 
        stats_print(&stats);

        printf("  Temps d'exécution    : %.3f ms\n", end_time - start_time);
 
    } else if (strcmp(config.mode, "process") == 0) {

        printf("\nMode choisi: traitement multiprocessus avec pipe\n");
 
        start_time = get_time_ms();
 
        if (run_process_mode(config.input_file, config.process_count, &stats) != 0) {

            return 1;

        }
 
        end_time = get_time_ms();
 
        printf("\nRésultat final calculé par le processus père:\n");

        stats_print(&stats);

        printf("  Temps d'exécution    : %.3f ms\n", end_time - start_time);
 
    } else if (strcmp(config.mode, "shm") == 0) {

        printf("\nMode choisi: traitement multiprocessus avec mémoire partagée\n");
 
        start_time = get_time_ms();
 
        if (run_shared_memory_process_mode(config.input_file, config.process_count, &stats) != 0) {

            return 1;

        }
 
        end_time = get_time_ms();
 
        printf("\nRésultat final lu depuis la mémoire partagée:\n");

        stats_print(&stats);

        printf("  Temps d'exécution    : %.3f ms\n", end_time - start_time);
 
    } else if (strcmp(config.mode, "mq") == 0) {

        printf("\nMode choisi: traitement multiprocessus avec message queue\n");
 
        start_time = get_time_ms();
 
        if (run_message_queue_process_mode(config.input_file, config.process_count, &stats) != 0) {

            return 1;

        }
 
        end_time = get_time_ms();
 
        printf("\nRésultat final reçu depuis la message queue:\n");

        stats_print(&stats);

        printf("  Temps d'exécution    : %.3f ms\n", end_time - start_time);
 
    } else if (strcmp(config.mode, "thread") == 0) {

        printf("\nMode choisi: traitement multithread\n");
 
        start_time = get_time_ms();
 
        if (run_thread_mode(config.input_file, config.thread_count, &stats) != 0) {

            return 1;

        }
 
        end_time = get_time_ms();
 
        printf("\nRésultat final calculé par les threads:\n");

        stats_print(&stats);

        printf("  Temps d'exécution    : %.3f ms\n", end_time - start_time);
 
    } else if (strcmp(config.mode, "hybrid") == 0) {

        printf("\nMode choisi: traitement hybride multiprocessus + multithreads\n");
 
        start_time = get_time_ms();
 
        if (run_hybrid_mode(config.input_file, config.process_count, config.thread_count, &stats) != 0) {

            return 1;

        }
 
        end_time = get_time_ms();
 
        printf("\nRésultat final calculé par le mode hybride:\n");

        stats_print(&stats);

        printf("  Temps d'exécution    : %.3f ms\n", end_time - start_time);
 
    } else if (strcmp(config.mode, "exec") == 0) {

        printf("\nMode choisi: recouvrement avec solution logicielle existante\n");
 
        start_time = get_time_ms();
 
        if (run_exec_mode(config.input_file) != 0) {

            return 1;

        }
 
        end_time = get_time_ms();
 
        printf("  Temps d'exécution    : %.3f ms\n", end_time - start_time);
 
    } else if (strcmp(config.mode, "barber") == 0) {

        printf("\nMode choisi: simulation de synchronisation classique\n");
 
        start_time = get_time_ms();
 
        if (run_barber_simulation() != 0) {

            return 1;

        }
 
        end_time = get_time_ms();
 
        printf("  Temps d'exécution    : %.3f ms\n", end_time - start_time);
 
    } else {

        fprintf(stderr, "\nErreur: mode '%s' pas encore implémenté.\n", config.mode);

        fprintf(stderr, "Modes disponibles maintenant: sequential, process, shm, mq, thread, hybrid, exec, barber\n");

        return 1;

    }
 
    return 0;

}

