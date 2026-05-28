
#include <stdio.h>

#include <stdlib.h>

#include <unistd.h>

#include <sys/wait.h>
 
#include "process_mode.h"

#include "file_processor.h"
 
int run_process_mode(const char *file_path, int process_count, FileStats *final_stats) {

    pid_t *pids = malloc(sizeof(pid_t) * process_count);
 
    if (pids == NULL) {

        perror("malloc");

        return -1;

    }
 
    stats_init(final_stats);
 
    printf("\nCréation de %d processus fils avec fork()\n", process_count);
 
    for (int i = 0; i < process_count; i++) {

        pid_t pid = fork();
 
        if (pid < 0) {

            perror("fork");

            free(pids);

            return -1;

        }
 
        if (pid == 0) {

            FileStats local_stats;
 
            printf("Fils %d: PID=%d, PPID=%d\n", i + 1, getpid(), getppid());
 
            if (process_file_sequential(file_path, &local_stats) != 0) {

                exit(1);

            }
 
            printf("Fils %d terminé: lignes=%ld, mots=%ld, caractères=%ld\n",

                   i + 1,

                   local_stats.lines,

                   local_stats.words,

                   local_stats.characters);
 
            exit(0);

        }
 
        pids[i] = pid;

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
 
    /*

     * Version pédagogique initiale:

     * Les fils affichent leurs résultats, mais le père ne les récupère pas encore.

     * La récupération réelle sera faite dans l'étape suivante avec pipe/mémoire partagée.

     */

    return process_file_sequential(file_path, final_stats);

}

