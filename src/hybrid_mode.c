
#include <stdio.h>

#include <stdlib.h>

#include <unistd.h>

#include <sys/wait.h>

#include <pthread.h>
 
#include "hybrid_mode.h"

#include "file_processor.h"
 
typedef struct {

    int process_index;

    int thread_index;

    const char *file_path;

    long start_line;

    long end_line;

    FileStats stats;

} HybridThreadTask;
 
static void *hybrid_thread_worker(void *arg) {

    HybridThreadTask *task = (HybridThreadTask *)arg;
 
    printf("Processus %d / Thread %d: TID=%lu, lignes %ld-%ld\n",

           task->process_index,

           task->thread_index,

           (unsigned long)pthread_self(),

           task->start_line,

           task->end_line);
 
    if (process_file_line_range(task->file_path, task->start_line, task->end_line, &task->stats) != 0) {

        pthread_exit((void *)1);

    }
 
    printf("Processus %d / Thread %d terminé: lignes=%ld, mots=%ld, caractères=%ld\n",

           task->process_index,

           task->thread_index,

           task->stats.lines,

           task->stats.words,

           task->stats.characters);
 
    pthread_exit(0);

}
 
static int run_threads_inside_process(

    const char *file_path,

    int process_index,

    int thread_count,

    long process_start_line,

    long process_end_line,

    FileStats *process_stats

) {

    pthread_t *threads = malloc(sizeof(pthread_t) * thread_count);

    HybridThreadTask *tasks = malloc(sizeof(HybridThreadTask) * thread_count);
 
    if (threads == NULL || tasks == NULL) {

        perror("malloc");

        free(threads);

        free(tasks);

        return -1;

    }
 
    stats_init(process_stats);
 
    long total_process_lines = process_end_line - process_start_line + 1;

    long base_lines = total_process_lines / thread_count;

    long remaining_lines = total_process_lines % thread_count;

    long current_start = process_start_line;
 
    for (int i = 0; i < thread_count; i++) {

        long lines_for_thread = base_lines + (i < remaining_lines ? 1 : 0);

        long start_line = current_start;

        long end_line = current_start + lines_for_thread - 1;

        current_start = end_line + 1;
 
        tasks[i].process_index = process_index;

        tasks[i].thread_index = i + 1;

        tasks[i].file_path = file_path;

        tasks[i].start_line = start_line;

        tasks[i].end_line = end_line;

        stats_init(&tasks[i].stats);
 
        if (lines_for_thread <= 0) {

            continue;

        }
 
        if (pthread_create(&threads[i], NULL, hybrid_thread_worker, &tasks[i]) != 0) {

            perror("pthread_create");

            free(threads);

            free(tasks);

            return -1;

        }

    }
 
    for (int i = 0; i < thread_count; i++) {

        long lines_for_thread = tasks[i].end_line - tasks[i].start_line + 1;
 
        if (lines_for_thread <= 0) {

            continue;

        }
 
        void *thread_result;

        pthread_join(threads[i], &thread_result);
 
        if (thread_result != 0) {

            fprintf(stderr, "Erreur: processus %d, thread %d terminé avec erreur.\n",

                    process_index,

                    i + 1);

            free(threads);

            free(tasks);

            return -1;

        }
 
        stats_add(process_stats, &tasks[i].stats);

    }
 
    free(threads);

    free(tasks);
 
    return 0;

}
 
int run_hybrid_mode(const char *file_path, int process_count, int thread_count, FileStats *final_stats) {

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
 
    printf("\nCréation de %d processus avec fork()\n", process_count);

    printf("Chaque processus crée %d threads avec pthread_create()\n", thread_count);

    printf("Communication parent/fils utilisée: pipe()\n");

    printf("Découpage du fichier: %ld lignes\n", total_lines);
 
    long base_lines = total_lines / process_count;

    long remaining_lines = total_lines % process_count;

    long current_start = 1;
 
    for (int i = 0; i < process_count; i++) {

        long lines_for_process = base_lines + (i < remaining_lines ? 1 : 0);

        long start_line = current_start;

        long end_line = current_start + lines_for_process - 1;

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

            FileStats process_stats;
 
            close(pipes[i][0]);
 
            printf("Fils %d: PID=%d, PPID=%d, lignes %ld-%ld\n",

                   i + 1,

                   getpid(),

                   getppid(),

                   start_line,

                   end_line);
 
            if (run_threads_inside_process(

                    file_path,

                    i + 1,

                    thread_count,

                    start_line,

                    end_line,
&process_stats

                ) != 0) {

                close(pipes[i][1]);

                exit(1);

            }
 
            if (write(pipes[i][1], &process_stats, sizeof(FileStats)) == -1) {

                perror("write pipe");

                close(pipes[i][1]);

                exit(1);

            }
 
            printf("Fils %d terminé: résultat envoyé au père via pipe\n", i + 1);
 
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

