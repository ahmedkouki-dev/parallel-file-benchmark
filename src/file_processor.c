
#include <stdio.h>

#include <ctype.h>

#include "file_processor.h"
 
void stats_init(FileStats *stats) {

    stats->lines = 0;

    stats->words = 0;

    stats->characters = 0;

}
 
void stats_add(FileStats *dest, const FileStats *src) {

    dest->lines += src->lines;

    dest->words += src->words;

    dest->characters += src->characters;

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
 
long count_total_lines(const char *file_path) {

    FILE *file = fopen(file_path, "r");
 
    if (file == NULL) {

        perror("Erreur ouverture fichier");

        return -1;

    }
 
    long lines = 0;

    int c;

    int last_char_was_newline = 1;
 
    while ((c = fgetc(file)) != EOF) {

        if (c == '\n') {

            lines++;

            last_char_was_newline = 1;

        } else {

            last_char_was_newline = 0;

        }

    }
 
    if (!last_char_was_newline) {

        lines++;

    }
 
    fclose(file);

    return lines;

}
 
int process_file_line_range(const char *file_path, long start_line, long end_line, FileStats *stats) {

    FILE *file = fopen(file_path, "r");
 
    if (file == NULL) {

        perror("Erreur ouverture fichier");

        return -1;

    }
 
    stats_init(stats);
 
    long current_line = 1;

    int c;

    int in_word = 0;

    int line_has_content = 0;
 
    while ((c = fgetc(file)) != EOF) {

        if (current_line >= start_line && current_line <= end_line) {

            stats->characters++;
 
            if (!isspace(c)) {

                line_has_content = 1;

            }
 
            if (isspace(c)) {

                in_word = 0;

            } else if (!in_word) {

                in_word = 1;

                stats->words++;

            }
 
            if (c == '\n') {

                stats->lines++;

                current_line++;

                in_word = 0;

                line_has_content = 0;

            }

        } else {

            if (c == '\n') {

                current_line++;

            }

        }
 
        if (current_line > end_line) {

            break;

        }

    }
 
    if (current_line >= start_line && current_line <= end_line && line_has_content) {

        stats->lines++;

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

