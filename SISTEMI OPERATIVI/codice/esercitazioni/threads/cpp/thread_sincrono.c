#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

// questa variabile che e' globale sara' condivisa 
// con tutti i thread che verranno creati
int sum;

void* runner(void* param);

int main(int argc, char* argv[]) {

    if (argc < 2 || argv[1] == NULL) {
        fprintf(stderr, "[Error]: Usage:\n\t./thread_sincrono <INT>\n");
        exit(1);
    }
    
    // identificatore del thread
    pthread_t tid;

    // attributi del thread
    pthread_attr_t attr;

    // imposto gli attributi predefiniti del thread
    pthread_attr_init(&attr);

    // creo il thread
    pthread_create(&tid, &attr, runner, argv[1]);

    // attendo che il thread figlio finisca
    pthread_join(tid, NULL);

    printf("sum = %d\n", sum);

    return 0;

}

void* runner(void* param) {
    int i, upper = atoi(param);
    sum = 0;
    for (i = 1; i <= upper; ++i) {
        sum += i;
    }

    pthread_exit(0);
}
