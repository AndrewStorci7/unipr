#include <stdio.h>
#include <stdlib.h>
#include <threads.h>

void pickup(struct monitor*, const int i);
void putdown(struct monitor*, const int i);
void test(struct monitor*, const int i);

struct monitor {
    // stati dei filosofi
    enum { THINKING, HUNGRY, EATING } state[5];

    // condizioni per ogni singolo filosofo
    cnd_t self[5];

} philosophers;

void pickup(struct monitor* m, const int i) {
    m->state[i] = HUNGRY;
    test(m, i);

    if (m->state[i] != EATING) {
        // m->self[i].wait();
        cnd_wait(m->self[i]);
    }
}

void putdown(struct monitor* MonitorPhilosophers, const int i) {

}

void test(struct monitor* MonitorPhilosophers, const int i) {

}

int main(int argc, char* argv[]) {


}