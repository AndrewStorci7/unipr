#include <sys/wait.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int value = 5;

int main() {

    // PID del processo da salvare
    pid_t pid;

    // facendo la fork creo un processo figlio
    pid = fork();

    // gestione dell'errore nella generazione
    // del processo figlio
    if (pid < 0) {
        perror("Errore nella creazione di un processo figlio\n");
        return 1;
    }

    if (pid == 0) { /* Processo figlio */

        // eseguo le istruzioni nel processo figlio
        printf("\tSono nel processo figlio\n");
        // printf("\tEsecuzione di ls: ");
        // execlp("/bin/ls", "ls", NULL);
        
        value += 5;
        printf("\t(processo figlio) value = %d\n", value);

        // termino il processo
        exit(0);
    } else { /* Processo padre */
        printf("Sono nel processo padre\n");
        // con wait attendo che il processo figlio termini
        wait(NULL);
        printf("Processo figlio terminato\n");

        printf("(processo padre) value = %d\n", value);
    }

    return 0;
}