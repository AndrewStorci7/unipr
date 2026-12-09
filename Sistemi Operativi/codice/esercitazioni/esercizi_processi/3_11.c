#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

int main() {

    int i = 0;
    pid_t pid, pid1;

    for (i = 0; i < 4; ++i) {
        pid = fork();
        pid1 = getpid();
        printf("%d, (%d): Creazione processo\n", pid1, pid);
    }

    return 0;
}