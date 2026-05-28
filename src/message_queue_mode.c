
#include <stdio.h>

#include <stdlib.h>

#include <string.h>

#include <unistd.h>

#include <sys/wait.h>

#include <mqueue.h>

#include <fcntl.h>

#include <errno.h>
 
#include "message_queue_mode.h"

#include "file_processor.h"
 
typedef struct {

    int child_index;

    pid_t pid;

    long start_line;

    long end_line;

    FileStats stats;

} QueueMessage;
 
int run_message_queue_process_mode(const char *file_path, int process_count, FileStats *final_stats) {

    if (process_count > 10) {

        fprintf(stderr, "Erreur: le mode message queue accepte au maximum 10 processus dans cette version.\n");

        return -1;

    }
 
    pid_t *pids = malloc(sizeof(pid_t) * process_count);
 
    if (pids == NULL) {

        perror("malloc");

        return -1;

    }
 
    stats_init(final_stats);
 
    long total_lines = count_total_lines(file_path);
 
    if (total_lines < 0) {

        free(pids);

        return -1;

    }
 
    if (total_lines == 0) {

        printf("\nFichier vide.\n");

        free(pids);

        return 0;

    }
 
    char queue_name[64];

    snprintf(queue_name, sizeof(queue_name), "/pfb_queue_%d", getpid());
 
    struct mq_attr attr;

    memset(&attr, 0, sizeof(attr));

    attr.mq_flags = 0;

    attr.mq_maxmsg = 10;

    attr.mq_msgsize = sizeof(QueueMessage);

    attr.mq_curmsgs = 0;
 
    mq_unlink(queue_name);
 
    mqd_t queue = mq_open(queue_name, O_CREAT | O_RDWR, 0600, &attr);
 
    if (queue == (mqd_t)-1) {

        perror("mq_open");

        free(pids);

        return -1;

    }
 
    printf("\nCréation de %d processus fils avec fork()\n", process_count);

    printf("Communication IPC utilisée: POSIX message queue mq_send()/mq_receive()\n");

    printf("Nom de la file de messages: %s\n", queue_name);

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

            mq_close(queue);

            mq_unlink(queue_name);

            free(pids);

            return -1;

        }
 
        if (pid == 0) {

            QueueMessage message;

            memset(&message, 0, sizeof(message));
 
            message.child_index = i + 1;

            message.pid = getpid();

            message.start_line = start_line;

            message.end_line = end_line;
 
            printf("Fils %d: PID=%d, PPID=%d, lignes %ld-%ld\n",

                   i + 1,

                   getpid(),

                   getppid(),

                   start_line,

                   end_line);
 
            if (process_file_line_range(file_path, start_line, end_line, &message.stats) != 0) {

                mq_close(queue);

                exit(1);

            }
 
            if (mq_send(queue, (const char *)&message, sizeof(message), 0) == -1) {

                perror("mq_send");

                mq_close(queue);

                exit(1);

            }
 
            printf("Fils %d: message envoyé au père via message queue\n", i + 1);
 
            mq_close(queue);

            exit(0);

        }
 
        pids[i] = pid;

    }
 
    for (int i = 0; i < process_count; i++) {

        QueueMessage received_message;

        ssize_t bytes_read = mq_receive(queue, (char *)&received_message, sizeof(received_message), NULL);
 
        if (bytes_read == -1) {

            perror("mq_receive");

            mq_close(queue);

            mq_unlink(queue_name);

            free(pids);

            return -1;

        }
 
        printf("Père: message reçu du fils %d PID=%d, lignes %ld-%ld\n",

               received_message.child_index,

               received_message.pid,

               received_message.start_line,

               received_message.end_line);
 
        printf("      résultat reçu: lignes=%ld, mots=%ld, caractères=%ld\n",

               received_message.stats.lines,

               received_message.stats.words,

               received_message.stats.characters);
 
        stats_add(final_stats, &received_message.stats);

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
 
    mq_close(queue);

    mq_unlink(queue_name);

    free(pids);
 
    return 0;

}

