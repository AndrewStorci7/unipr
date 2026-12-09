/// ESEMPIO DI SEMAFORO DOVE VIENE INIZIALIZZATO 
/// A 0 POSTI DISPONIBILI, PERCIO' AL PRIMO `sem_wait()`
/// CHE INCONTRA IL THREAD RIMANE IN ATTESA FINO A CHE
/// UN POSTO VENGA LIBERATO (come avviene nella fuzione `S2`)

#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

sem_t synch;

void* S1(void* args) {

    printf("Entro dentro S1\n");
    // aspetto fino a che la risorsa non e' disponibile
    // sem_wait(&synch);
    printf("S1 eseguita\n");
    // rilascio il semaforo per questo thread
    sem_post(&synch);
}

void* S2(void* args) {

    printf("Entro dentro S2\n");
    // aspetto fino a che la risorsa non e' disponibile
    sem_wait(&synch);
    printf("S2 eseguita\n");
    // rilascio il semaforo per questo thread
    sem_post(&synch);
}

int main(int arc, char* argv[]) {

    // inizializzazione di un semaforo con 0 posti liberi
    sem_init(&synch, 0, 0);

    pthread_t t1, t2;
    pthread_create(&t2, NULL, S2, NULL);
    pthread_create(&t1, NULL, S1, NULL);
    
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    return 0;
}