#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int fd[2];
    pid_t pid;

    if (pipe(fd) == -1) {
        perror("pipe");
        return 1;
    }

    pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        char c;
        close(fd[1]);
        while (read(fd[0], &c, 1) > 0) {
            c = (char)toupper((unsigned char)c);
            write(STDOUT_FILENO, &c, 1);
        }
        close(fd[0]);
        _exit(0);
    }

    close(fd[0]);
    const char *text = "My PaSsW0Rd Is WhERE_1s_My_b@nAn@_52_67\n";
    write(fd[1], text, strlen(text));
    close(fd[1]);

    wait(NULL);
    return 0;
}
