
#include <stdio.h>

#include <stdlib.h>

#include <string.h>

#include "config.h"
 
void config_init(Config *config) {

    strcpy(config->input_file, "");

    strcpy(config->mode, "sequential");

    config->process_count = 1;

    config->thread_count = 1;

}
 
void config_print_usage(const char *program_name) {

    printf("Usage:\n");

    printf("  %s -f <file> -m <mode> -p <processes> -t <threads>\n\n", program_name);
 
    printf("Options:\n");

    printf("  -f   input file path\n");

    printf("  -m   execution mode: sequential, process, shm, mq, thread, hybrid, exec, barber\n");

    printf("  -p   number of processes\n");

    printf("  -t   number of threads\n");

    printf("  -h   show help\n\n");
 
    printf("Example:\n");

    printf("  %s -f data/test.txt -m process -p 4 -t 1\n", program_name);

}
 
int config_parse(Config *config, int argc, char *argv[]) {

    config_init(config);
 
    for (int i = 1; i < argc; i++) {

        if (strcmp(argv[i], "-h") == 0) {

            config_print_usage(argv[0]);

            return 1;

        } else if (strcmp(argv[i], "-f") == 0) {

            if (i + 1 >= argc) {

                fprintf(stderr, "Erreur: option -f nécessite un fichier.\n");

                return -1;

            }

            strncpy(config->input_file, argv[++i], MAX_PATH_LENGTH - 1);

            config->input_file[MAX_PATH_LENGTH - 1] = '\0';

        } else if (strcmp(argv[i], "-m") == 0) {

            if (i + 1 >= argc) {

                fprintf(stderr, "Erreur: option -m nécessite un mode.\n");

                return -1;

            }

            strncpy(config->mode, argv[++i], MAX_MODE_LENGTH - 1);

            config->mode[MAX_MODE_LENGTH - 1] = '\0';

        } else if (strcmp(argv[i], "-p") == 0) {

            if (i + 1 >= argc) {

                fprintf(stderr, "Erreur: option -p nécessite un nombre.\n");

                return -1;

            }

            config->process_count = atoi(argv[++i]);

        } else if (strcmp(argv[i], "-t") == 0) {

            if (i + 1 >= argc) {

                fprintf(stderr, "Erreur: option -t nécessite un nombre.\n");

                return -1;

            }

            config->thread_count = atoi(argv[++i]);

        } else {

            fprintf(stderr, "Erreur: option inconnue: %s\n", argv[i]);

            config_print_usage(argv[0]);

            return -1;

        }

    }
 
    if (strlen(config->input_file) == 0) {

        fprintf(stderr, "Erreur: fichier d'entrée obligatoire avec -f.\n");

        config_print_usage(argv[0]);

        return -1;

    }
 
    if (config->process_count <= 0) {

        fprintf(stderr, "Erreur: le nombre de processus doit être > 0.\n");

        return -1;

    }
 
    if (config->thread_count <= 0) {

        fprintf(stderr, "Erreur: le nombre de threads doit être > 0.\n");

        return -1;

    }
 
    return 0;

}
 
void config_print(const Config *config) {

    printf("Configuration du projet:\n");

    printf("  Fichier d'entrée     : %s\n", config->input_file);

    printf("  Mode d'exécution     : %s\n", config->mode);

    printf("  Nombre de processus  : %d\n", config->process_count);

    printf("  Nombre de threads    : %d\n", config->thread_count);

}

