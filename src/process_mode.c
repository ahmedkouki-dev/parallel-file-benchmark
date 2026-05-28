
#include <stdio.h>

#include <stdlib.h>

#include <unistd.h>

#include <sys/wait.h>
 
#include "process_mode.h"

#include "file_processor.h"
 
int run_process_mode(const char *file_path, int process_count, FileStats *final_stats) {

    pid_t *pids = malloc(sizeof(pid_t) * process_count);

    int (*pipes)[2] = malloc(sizeof(int[2]) * process_count);
 
    if (pids == NULL || pipes == NULL) {

        perror("malloc");

        free(pids);

        free(pipes);

        return -1;

    }
 
    stats_init(final_stats);
 
    long total_lines = count_total_lines(file_path);
 
    if (total_lines < 0) {

        free(pids);

        free(pipes);

        return -1;

    }
 
    if (total_lines == 0) {

        printf("\nFichier vide.\n");

        free(pids);

        free(pipes);

        return 0;

    }
 
    printf("\nCréation de %d processus fils avec fork()\n", process_count);

    printf("Communication IPC utilisée: pipe()\n");

    printf("Découpage du fichier: %ld lignes\n", total_lines);
 
    long base_lines = total_lines / process_count;

    long remaining_lines = total_lines % process_count;

    long current_start = 1;
 
    for (int i = 0; i < process_count; i++) {

        long lines_for_child = base_lines + (i < remaining_lines ? 1 : 0);

        long start_line = current_start;

        long end_line = current_start + lines_for_child - 1;

        current_start = end_line + 1;
 
        if (pipe(pipes[i]) == -1) {

            perror("pipe");

            free(pids);

            free(pipes);

            return -1;

        }
 
        pid_t pid = fork();
 
        if (pid < 0) {

            perror("fork");

            free(pids);

            free(pipes);

            return -1;

        }
 
        if (pid == 0) {

            FileStats local_stats;
 
            close(pipes[i][0]);
 
            printf("Fils %d: PID=%d, PPID=%d, lignes %ld-%ld\n",

                   i + 1,

                   getpid(),

                   getppid(),

                   start_line,

                   end_line);
 
            if (process_file_line_range(file_path, start_line, end_line, &local_stats) != 0) {

                close(pipes[i][1]);

                exit(1);

            }
 
            printf("Fils %d terminé: lignes=%ld, mots=%ld, caractères=%ld\n",

                   i + 1,

                   local_stats.lines,

                   local_stats.words,

                   local_stats.characters);
 
            if (write(pipes[i][1], &local_stats, sizeof(FileStats)) == -1) {

                perror("write pipe");

                close(pipes[i][1]);

                exit(1);

            }
 
            close(pipes[i][1]);

            exit(0);

        }
 
        pids[i] = pid;

        close(pipes[i][1]);

    }
 
    for (int i = 0; i < process_count; i++) {

        FileStats child_stats;

        ssize_t bytes_read = read(pipes[i][0], &child_stats, sizeof(FileStats));
 
        if (bytes_read == sizeof(FileStats)) {

            stats_add(final_stats, &child_stats);

            printf("Père: résultat reçu du fils %d via pipe\n", i + 1);

        } else {

            fprintf(stderr, "Père: erreur lecture pipe du fils %d\n", i + 1);

        }
 
        close(pipes[i][0]);

    }
 
    for (int i = 0; i < process_count; i++) {

        int status;

        waitpid(pids[i], &status, 0);
 
        if (WIFEXITED(status)) {

            printf("Père: fils PID=%d terminé avec code=%d\n",

                   pids[i],

                   WEXITSTATUS(status));

        } else {

            printf("Père: fils PID=%d terminé anormalement\n", pids[i]);

        }

    }
 
    free(pids);

    free(pipes);
 
    return 0;

}

