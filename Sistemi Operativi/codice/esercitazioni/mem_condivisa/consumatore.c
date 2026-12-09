#include <stdio.h>
#include <fcntl.h>
#include <sys/mman.h>

int main() {

    // dimensione in byte, dell'oggetto memoria condivisa
    const int SIZE = 4096;

    // nome della zona di memoria condivisa
    const char* name = "AS";

    // descrittore del file
    int fd;

    // puntatore della zona di memoria da scrivere
    char *ptr;

    // creo la memoria condivisa e il suo descrittore
    // lo salvo nella variabile
    fd = shm_open(name, O_RDONLY, 0666);

    ptr = (char*) mmap(0, SIZE, PROT_READ, MAP_SHARED, fd, 0);

    printf("%s", (char*) ptr);

    shm_unlink(name);

    return 0;

}