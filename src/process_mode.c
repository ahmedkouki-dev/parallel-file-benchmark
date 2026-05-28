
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
 
    printf("\nCréation de %d processus fils avec fork()\n", process_count);

    printf("Communication IPC utilisée: pipe()\n");
 
    for (int i = 0; i < process_count; i++) {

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
 
            printf("Fils %d: PID=%d, PPID=%d\n", i + 1, getpid(), getppid());
 
            if (process_file_sequential(file_path, &local_stats) != 0) {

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

            final_stats->lines += child_stats.lines;

            final_stats->words += child_stats.words;

            final_stats->characters += child_stats.characters;
 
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
 
    /*

     * Remarque:

     * Pour l'instant, chaque fils traite tout le fichier.

     * Donc le résultat final est multiplié par process_count.

     * Dans l'étape suivante, on divisera le fichier en parties.

     */

    return 0;

}

