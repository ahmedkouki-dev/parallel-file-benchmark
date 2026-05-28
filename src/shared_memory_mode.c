
#include <stdio.h>

#include <stdlib.h>

#include <unistd.h>

#include <sys/wait.h>

#include <sys/mman.h>

#include <semaphore.h>
 
#include "shared_memory_mode.h"

#include "file_processor.h"
 
typedef struct {

    FileStats total_stats;

    sem_t semaphore;

} SharedData;
 
int run_shared_memory_process_mode(const char *file_path, int process_count, FileStats *final_stats) {

    pid_t *pids = malloc(sizeof(pid_t) * process_count);
 
    if (pids == NULL) {

        perror("malloc");

        return -1;

    }
 
    SharedData *shared_data = mmap(

        NULL,

        sizeof(SharedData),

        PROT_READ | PROT_WRITE,

        MAP_SHARED | MAP_ANONYMOUS,

        -1,

        0

    );
 
    if (shared_data == MAP_FAILED) {

        perror("mmap");

        free(pids);

        return -1;

    }
 
    stats_init(&shared_data->total_stats);
 
    if (sem_init(&shared_data->semaphore, 1, 1) == -1) {

        perror("sem_init");

        munmap(shared_data, sizeof(SharedData));

        free(pids);

        return -1;

    }
 
    long total_lines = count_total_lines(file_path);
 
    if (total_lines < 0) {

        sem_destroy(&shared_data->semaphore);

        munmap(shared_data, sizeof(SharedData));

        free(pids);

        return -1;

    }
 
    if (total_lines == 0) {

        printf("\nFichier vide.\n");

        stats_init(final_stats);

        sem_destroy(&shared_data->semaphore);

        munmap(shared_data, sizeof(SharedData));

        free(pids);

        return 0;

    }
 
    printf("\nCréation de %d processus fils avec fork()\n", process_count);

    printf("Communication IPC utilisée: mémoire partagée mmap()\n");

    printf("Synchronisation utilisée: sémaphore POSIX sem_t\n");

    printf("Découpage du fichier: %ld lignes\n", total_lines);
 
    long base_lines = total_lines / process_count;

    long remaining_lines = total_lines % process_count;

    long current_start = 1;
 
    for (int i = 0; i < process_count; i++) {

        long lines_for_child = base_lines + (i < remaining_lines ? 1 : 0);

        long start_line = current_start;

        long end_line = current_start + lines_for_child - 1;

        current_start = end_line + 1;
 
        pid_t pid = fork();
 
        if (pid < 0) {

            perror("fork");

            sem_destroy(&shared_data->semaphore);

            munmap(shared_data, sizeof(SharedData));

            free(pids);

            return -1;

        }
 
        if (pid == 0) {

            FileStats local_stats;
 
            printf("Fils %d: PID=%d, PPID=%d, lignes %ld-%ld\n",

                   i + 1,

                   getpid(),

                   getppid(),

                   start_line,

                   end_line);
 
            if (process_file_line_range(file_path, start_line, end_line, &local_stats) != 0) {

                exit(1);

            }
 
            printf("Fils %d: attente du sémaphore...\n", i + 1);
 
            sem_wait(&shared_data->semaphore);
 
            printf("Fils %d: section critique, écriture en mémoire partagée\n", i + 1);

            stats_add(&shared_data->total_stats, &local_stats);
 
            sem_post(&shared_data->semaphore);
 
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
 
    *final_stats = shared_data->total_stats;
 
    sem_destroy(&shared_data->semaphore);

    munmap(shared_data, sizeof(SharedData));

    free(pids);
 
    return 0;

}

