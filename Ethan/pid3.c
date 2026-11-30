#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int status;
    pid_t pid = fork();

    if (pid == 0) {
        printf("Child: Starting a slow command...\n");
        execlp("sleep", "sleep", "2", NULL);
        exit(EXIT_FAILURE);
    } 
    else if (pid > 0) {
        printf("Parent: I am NOT waiting. I am doing other work right now!\n");

        while (waitpid(pid, &status, WNOHANG) == 0) {
            printf("Parent: Still working...\n");
            sleep(1);
        }

        printf("Parent: Child finally finished. Cleaning up.\n");
    }

    return 0;
}