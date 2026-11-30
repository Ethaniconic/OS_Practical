#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } 
    else if (pid == 0) {
        char *args[] = {"ls", "-l", "-a", NULL};
        execvp(args[0], args);

        perror("Exec failed");
        exit(EXIT_FAILURE);
    } 
    else {
        int status;
        waitpid(pid, &status, 0);
        printf("Parent: Child process finished.\n");
        exit(EXIT_SUCCESS);
    }
}