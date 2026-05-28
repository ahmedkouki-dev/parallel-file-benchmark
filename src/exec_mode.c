
#include <stdio.h>

#include <stdlib.h>

#include <unistd.h>

#include <sys/wait.h>
 
#include "exec_mode.h"
 
int run_exec_mode(const char *file_path) {

    printf("\nRecouvrement avec fork() + execlp()\n");

    printf("Commande Linux exécutée: wc -l -w -m %s\n", file_path);
 
    pid_t pid = fork();
 
    if (pid < 0) {

        perror("fork");

        return -1;

    }
 
    if (pid == 0) {

        printf("Fils: PID=%d, PPID=%d\n", getpid(), getppid());

        printf("Fils: remplacement du code par la commande wc avec execlp()\n\n");
 
        execlp("wc", "wc", "-l", "-w", "-m", file_path, NULL);
 
        perror("execlp");

        exit(1);

    }
 
    int status;

    waitpid(pid, &status, 0);
 
    if (WIFEXITED(status)) {

        printf("\nPère: le fils PID=%d est terminé avec code=%d\n",

               pid,

               WEXITSTATUS(status));
 
        if (WEXITSTATUS(status) != 0) {

            return -1;

        }

    } else {

        printf("\nPère: le fils PID=%d est terminé anormalement\n", pid);

        return -1;

    }
 
    return 0;

}

