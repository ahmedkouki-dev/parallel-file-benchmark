
#include <stdio.h>

#include <ctype.h>

#include "file_processor.h"
 
void stats_init(FileStats *stats) {

    stats->lines = 0;

    stats->words = 0;

    stats->characters = 0;

}
 
int process_file_sequential(const char *file_path, FileStats *stats) {

    FILE *file = fopen(file_path, "r");
 
    if (file == NULL) {

        perror("Erreur ouverture fichier");

        return -1;

    }
 
    stats_init(stats);
 
    int c;

    int in_word = 0;
 
    while ((c = fgetc(file)) != EOF) {

        stats->characters++;
 
        if (c == '\n') {

            stats->lines++;

        }
 
        if (isspace(c)) {

            in_word = 0;

        } else if (!in_word) {

            in_word = 1;

            stats->words++;

        }

    }
 
    fclose(file);

    return 0;

}
 
void stats_print(const FileStats *stats) {

    printf("\nRésultats du traitement:\n");

    printf("  Nombre de lignes     : %ld\n", stats->lines);

    printf("  Nombre de mots       : %ld\n", stats->words);

    printf("  Nombre de caractères : %ld\n", stats->characters);

}

