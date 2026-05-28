
#include <stdio.h>

#include <stdlib.h>

#include <pthread.h>

#include <unistd.h>
 
#include "thread_mode.h"

#include "file_processor.h"
 
typedef struct {

    int thread_index;

    const char *file_path;

    long start_line;

    long end_line;

    FileStats stats;

} ThreadTask;
 
void *thread_worker(void *arg) {

    ThreadTask *task = (ThreadTask *)arg;
 
    printf("Thread %d: TID=%lu, lignes %ld-%ld\n",

           task->thread_index,

           (unsigned long)pthread_self(),

           task->start_line,

           task->end_line);
 
    if (process_file_line_range(task->file_path, task->start_line, task->end_line, &task->stats) != 0) {

        pthread_exit((void *)1);

    }
 
    printf("Thread %d terminé: lignes=%ld, mots=%ld, caractères=%ld\n",

           task->thread_index,

           task->stats.lines,

           task->stats.words,

           task->stats.characters);
 
    pthread_exit(0);

}
 
int run_thread_mode(const char *file_path, int thread_count, FileStats *final_stats) {

    pthread_t *threads = malloc(sizeof(pthread_t) * thread_count);

    ThreadTask *tasks = malloc(sizeof(ThreadTask) * thread_count);
 
    if (threads == NULL || tasks == NULL) {

        perror("malloc");

        free(threads);

        free(tasks);

        return -1;

    }
 
    stats_init(final_stats);
 
    long total_lines = count_total_lines(file_path);
 
    if (total_lines < 0) {

        free(threads);

        free(tasks);

        return -1;

    }
 
    if (total_lines == 0) {

        printf("\nFichier vide.\n");

        free(threads);

        free(tasks);

        return 0;

    }
 
    printf("\nCréation de %d threads avec pthread_create()\n", thread_count);

    printf("Synchronisation utilisée: pthread_join()\n");

    printf("Découpage du fichier: %ld lignes\n", total_lines);
 
    long base_lines = total_lines / thread_count;

    long remaining_lines = total_lines % thread_count;

    long current_start = 1;
 
    for (int i = 0; i < thread_count; i++) {

        long lines_for_thread = base_lines + (i < remaining_lines ? 1 : 0);

        long start_line = current_start;

        long end_line = current_start + lines_for_thread - 1;

        current_start = end_line + 1;
 
        tasks[i].thread_index = i + 1;

        tasks[i].file_path = file_path;

        tasks[i].start_line = start_line;

        tasks[i].end_line = end_line;

        stats_init(&tasks[i].stats);
 
        if (pthread_create(&threads[i], NULL, thread_worker, &tasks[i]) != 0) {

            perror("pthread_create");

            free(threads);

            free(tasks);

            return -1;

        }

    }
 
    for (int i = 0; i < thread_count; i++) {

        void *thread_result;

        pthread_join(threads[i], &thread_result);
 
        if (thread_result != 0) {

            fprintf(stderr, "Erreur: thread %d terminé avec erreur.\n", i + 1);

            free(threads);

            free(tasks);

            return -1;

        }
 
        stats_add(final_stats, &tasks[i].stats);

        printf("Main thread: résultat récupéré du thread %d\n", i + 1);

    }
 
    free(threads);

    free(tasks);
 
    return 0;

}

