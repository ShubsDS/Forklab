#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

extern char **environ;

int my_system(const char *cmd) {
    if (cmd == NULL) {
        return 1; 
    }

    pid_t pid = fork();
    if (pid < 0) {
        return -1;
    }

    if (pid == 0) {
        //p
        char* argv[] = { "sh", "-c", (char *)cmd, NULL};
        execve("/bin/sh", argv, environ);

        _exit(127); // execve failed

    }

    int status;
    for (;;) {
        if (waitpid(pid, &status, 0) < 0) {
            if (errno == EINTR) {
                continue; // Retry if interrupted by signal
            }
            return -1; // waitpid failed
        }
        break; // child successfully reaped
    }
    return status;
}
