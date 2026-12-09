#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>

int main() {

    // dimensione in byte, dell'oggetto memoria condivisa
    const int SIZE = 4096;

    // nome della zona di memoria condivisa
    const char* name = "AS";

    // messaggio 1
    const char* message_0 = "Hello";

    // messaggio 2
    const char* message_1 = "World!";

    // descrittore del file
    int fd;

    // puntatore della zona di memoria da scrivere
    char *ptr;

    // creo la memoria condivisa e il suo descrittore
    // lo salvo nella variabile
    fd = shm_open(name, O_CREAT | O_RDWR, 0666);

    ftruncate(fd, SIZE);

    ptr = (char*) mmap(0, SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);

    sprintf(ptr, "%s", message_0);

    ptr += strlen(message_0);

    sprintf(ptr, "%s", message_1);

    return 0;

}