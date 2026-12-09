#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RD_END 0
#define WR_END 1
#define BUFFER_SIZE 25

int main() {
    char write_msg[BUFFER_SIZE] = "Greetings";

    char read_msg[BUFFER_SIZE];

    int fd[2];

    pid_t pid;

    if (pipe(fd) == -1) {
        fprintf(stderr, "Pipe failed");
        return 1;
    }

    pid = fork();

    if (pid < 0) {
        perror("Errore nella creazione della pipe");
        exit(1);
    }

    if (pid == 0) { /* Processo figlio */
        // chiudo l'estremita' inutilizzata della pipe 
        close(fd[WR_END]);
        // leggo cio che il processo padre ha scritto
        // nell'estremita' di lettura
        read(fd[RD_END], read_msg, BUFFER_SIZE);
        
        printf("read %s\n", read_msg);

        close(fd[RD_END]);
    } else {
        // chiude l'estremita' inutilzzata della pipe
        // (quella di lettura)
        close(fd[RD_END]);
        // scrive nell'estremita' di scrittura della pipe
        // il messaggio presente in `write_msg` di N byte
        write(fd[WR_END], write_msg, strlen(write_msg) + 1);
        // chiudo anche l'ultima estremita' dato che
        // ho finito di utilizzarla
        close(fd[WR_END]);
    }

    return 0;
}