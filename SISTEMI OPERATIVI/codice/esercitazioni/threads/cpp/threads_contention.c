#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define THREADS_NUM 5

void* runner(void* param);

int main(int argc, char* argv[]) {

    int i, scope;

    pthread_t tid[THREADS_NUM];

    // attributi di default di un thread
    pthread_attr_t attr;

    // inizializzo gli attributi
    pthread_attr_init(&attr);

    if (pthread_attr_getscope(&attr, &scope) != 0) {
        fprintf(stderr, "Errore nell'acquisiszione dello scope del Thread\n");
        exit(1);
    } else {
        if (scope == PTHREAD_SCOPE_PROCESS) {
            printf("Thread scopo processo (pcs)");
        } else if (scope == PTHREAD_SCOPE_SYSTEM) {
            printf("Thread scopo sistema (scs)");
        } else {
            printf("Valore non ammesso");
        }
        printf("\n");
    }

    // imposto il thread a SCS (scopo di sistema)
    pthread_attr_setscope(&attr, PTHREAD_SCOPE_PROCESS);

    // creo n threads
    for (i = 0; i < THREADS_NUM; ++i) {
        pthread_create(&tid[i], &attr, runner, NULL);
    }

}

void* runner(void* param) {
    printf("Dio bestia\n");
    pthread_exit(0);
}