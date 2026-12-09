# Guida di Studio Avanzata: Capitolo 7 – Esempi di Sincronizzazione (Synchronization Examples)

Il presente materiale costituisce la dispensa ufficiale per lo studio del Capitolo 7 del corso di Sistemi Operativi. Il capitolo estende i fondamenti teorici esposti nel Capitolo 6 applicando i meccanismi di coordinamento a problemi classici della concorrenza, descrivendo l'implementazione della sincronizzazione all'interno dei kernel reali (Windows e Linux), analizzando le **interfacce di programmazione delle applicazioni** (Application Programming Interface, API) standard a livello utente (POSIX e Java) e introducendo paradigmi alternativi emergenti nei sistemi multicore.

---

## 7.1 Classici problemi di sincronizzazione (Classical Problems of Synchronization)

I problemi classici della sincronizzazione costituiscono una suite fondamentale di benchmark impiegata nella letteratura scientifica e industriale per collaudare e validare qualunque nuovo schema, primitiva o algoritmo di sincronizzazione e controllo della concorrenza. Tradizionalmente, le soluzioni canoniche a questi problemi vengono formulate mediante l'uso di semafori; tuttavia, nelle moderne implementazioni a livello applicativo o di sistema, i semafori binari sono frequentemente sostituiti da **lock mutex** (Mutex Locks).

---

### 7.1.1 Produttore/consumatore con memoria limitata (The Bounded-Buffer Problem)

#### Scopo e problema
Il **problema del buffer limitato** (Bounded-Buffer Problem) modella la cooperazione tra due classi di processi concorrenti che condividono una struttura dati tampone a capacità finita:
1. I processi **produttori** (producers), che generano record informativi e li depositano nel buffer.
2. I processi **consumatori** (consumers), che prelevano tali record per elaborarli.

Il problema richiede di garantire contemporaneamente:
- La **mutua esclusione** (mutual exclusion) nell'accesso alle strutture dati del buffer.
- La sincronizzazione per condizione: il produttore deve bloccarsi se il buffer è completamente pieno; il consumatore deve bloccarsi se il buffer è completamente vuoto.

#### Strutture dati coinvolte
Il buffer condiviso dispone di una capacità complessiva pari a \\(n\\) posizioni (slot), ciascuna in grado di contenere un singolo elemento. La coordinazione è gestita tramite tre semafori:
- `int n;` (dimensione totale del buffer).
- `semaphore mutex = 1;` — semaforo binario per garantire la mutua esclusione durante l'inserimento o l'estrazione degli elementi.
- `semaphore empty = n;` — **semaforo contatore** (counting semaphore) che traccia il numero di slot liberi (vuoti), inizializzato a \\(n\\).
- `semaphore full = 0;` — semaforo contatore che traccia il numero di slot occupati (pieni), inizializzato a 0.

#### Funzionamento passo per passo
La cooperazione si basa su una perfetta simmetria concettuale: il produttore "produce" posizioni piene per il consumatore, mentre il consumatore "produce" posizioni vuote per il produttore.

```c
/* Struttura del processo Produttore */
while (true) {
    /* ... produce un elemento in next_produced ... */

    wait(empty); /* Decrementa gli slot vuoti; blocca se empty == 0 (buffer pieno) */
    wait(mutex); /* Acquisisce l'accesso esclusivo al buffer condiviso */

    /* ... inserisce next_produced nel buffer ... */

    signal(mutex); /* Rilascia la mutua esclusione */
    signal(full);  /* Incrementa gli slot pieni; risveglia eventuali consumatori */
}
```


```c
/* Struttura del processo Consumatore */
while (true) {
    wait(full);  /* Decrementa gli slot pieni; blocca se full == 0 (buffer vuoto) */
    wait(mutex); /* Acquisisce l'accesso esclusivo al buffer condiviso */

    /* ... rimuove un elemento dal buffer e lo inserisce in next_consumed ... */

    signal(mutex); /* Rilascia la mutua esclusione */
    signal(empty); /* Incrementa gli slot vuoti; risveglia eventuali produttori */

    /* ... consuma l'elemento contenuto in next_consumed ... */
}
```


#### Vantaggi, svantaggi e casi limite
- **Vantaggi**: Disaccoppia la velocità di esecuzione del produttore da quella del consumatore entro il limite della capacità \\(n\\).
- **Svantaggi e anomalie**: L'ordine delle operazioni `wait` è critico. Se un processo inverte le chiamate (es. eseguendo prima `wait(mutex)` e poi `wait(empty)` o `wait(full)`), si incorre immediatamente in una situazione di **stallo** (deadlock): il processo bloccherebbe il mutex prima di scoprire che il buffer non può accogliere o fornire dati, impedendo alla controparte di accedere per liberare/riempire slot.

---

### 7.1.2 Il problema dei lettori-scrittori (The Readers-Writers Problem)

#### Scopo e problema
Il **problema dei lettori-scrittori** (Readers-Writers Problem) modella l'accesso concorrente a una base di dati o risorsa condivisa da parte di due categorie distinte di processi:
- **Lettori** (readers): processi abilitati esclusivamente alla lettura, che possono operare in parallelo senza alterare i dati.
- **Scrittori** (writers): processi che aggiornano la risorsa condivisa e richiedono pertanto accesso esclusivo assoluto (nessun altro scrittore o lettore può accedere simultaneamente).

#### Strutture dati coinvolte
- `semaphore rw_mutex = 1;` — semaforo binario comune a lettori e scrittori, utilizzato per la mutua esclusione delle scritture e per vincolare il primo e l'ultimo lettore.
- `semaphore mutex = 1;` — semaforo binario che protegge gli accessi concorrenti alla variabile di conteggio `read_count`.
- `int read_count = 0;` — intero che memorizza quanti processi lettore sono correntemente presenti nella sezione critica.

#### Funzionamento passo per passo (Prima variante / First Readers-Writers Problem)
Nella prima variante, nessun lettore viene fatto attendere a meno che uno scrittore non abbia già acquisito il lock. I lettori hanno quindi priorità assoluta.

```c
/* Struttura del processo Scrittore */
while (true) {
    wait(rw_mutex); /* Richiede accesso esclusivo assoluto */

    /* ... esecuzione dell'operazione di scrittura ... */

    signal(rw_mutex); /* Rilascio del lock */
}
```


```c
/* Struttura del processo Lettore */
while (true) {
    wait(mutex); /* Protegge l'aggiornamento di read_count */
    read_count++;
    if (read_count == 1) /* Il primo lettore deve bloccare gli scrittori */
        wait(rw_mutex);
    signal(mutex);

    /* ... esecuzione dell'operazione di lettura ... */

    wait(mutex); /* Protegge il decremento di read_count */
    read_count--;
    if (read_count == 0) /* L'ultimo lettore rilascia il vincolo per gli scrittori */
        signal(rw_mutex);
    signal(mutex);
}
```


#### Dinamica delle code e varianti del problema
1. **Accodamento**: Se uno scrittore è all'interno della sezione critica e arrivano \\(n\\) lettori, esattamente 1 lettore si accoda su `rw_mutex`, mentre gli altri \\(n - 1\\) lettori si accodano sul semaforo `mutex`.
2. **Prima variante (First Readers-Writers Problem)**: Rischio conclamato di **starvation degli scrittori** (writer starvation). Se sopraggiunge un flusso continuo di lettori, `read_count` non scende mai a 0 e lo scrittore attende indefinitamente.
3. **Seconda variante (Second Readers-Writers Problem)**: Stabilisce che, non appena uno scrittore è pronto a scrivere, nessun nuovo lettore ha il permesso di accedere alla risorsa condivisa. Questo elimina la fame dello scrittore ma introduce il rischio simmetrico di **starvation dei lettori** (reader starvation).
4. **Soluzione sistemica**: Molti sistemi risolvono queste asimmetrie implementando nativamente nel kernel i **lock per lettori-scrittori** (reader-writer locks) con politiche di scheduling bilanciate.

---

### 7.1.3 Il problema dei cinque filosofi (The Dining-Philosophers Problem)

#### Scopo e problema
Il **problema dei cinque filosofi** (Dining-Philosophers Problem) rappresenta la formalizzazione teorica della contesa per l'allocazione sincronizzata di risorse limitate tra processi concorrenti, in assenza di meccanismi di arbitraggio centrale. Cinque filosofi siedono attorno a un tavolo circolare con una ciotola di riso al centro; per mangiare, ciascun filosofo deve raccogliere entrambe le bacchette adiacenti (destra e sinistra) una alla volta.

```
                Filosofo 0
             [Bacchetta 0]
      Filosofo 4        Filosofo 1
 [Bacchetta 4]            [Bacchetta 1]
         Filosofo 3  Filosofo 2
     [Bacchetta 3]   [Bacchetta 2]
```

---

#### 7.1.3.1 Soluzione con uso di semafori (Semaphore Solution)

Ogni bacchetta è rappresentata da un semaforo binario:
`semaphore chopstick;` (inizializzati tutti a 1).

```c
/* Struttura del Filosofo i */
while (true) {
    wait(chopstick[i]);                 /* Raccoglie bacchetta sinistra */
    wait(chopstick[(i + 1) % 5]);       /* Raccoglie bacchetta destra */

    /* ... mangia ... */

    signal(chopstick[i]);               /* Rilascia bacchetta sinistra */
    signal(chopstick[(i + 1) % 5]);     /* Rilascia bacchetta destra */

    /* ... pensa ... */
}
```


##### Anomalie e tecniche di risoluzione dello stallo
La soluzione garantisce la mutua esclusione tra vicini, ma è soggetta a un **deadlock completo**: se tutti e 5 i filosofi acquisiscono simultaneamente la bacchetta sinistra, tutti i semafori `chopstick` assumono valore 0; ciascun filosofo rimarrà bloccato all'infinito nell'attesa della bacchetta destra. 

Strategie di prevenzione previste dal testo:
1. Consentire l'accesso al tavolo a un massimo di 4 filosofi contemporaneamente.
2. Permettere a un filosofo di raccogliere le bacchette solo se entrambe risultano disponibili contemporaneamente (operazione da compiersi in sezione critica protetta).
3. Introdurre una **soluzione asimmetrica**: i filosofi con indice dispari prendono prima la bacchetta sinistra e poi la destra, mentre i filosofi con indice pari prendono prima la bacchetta destra e poi la sinistra.

---

#### 7.1.3.2 Soluzione per mezzo di monitor (Monitor Solution)

La soluzione strutturata impone che un filosofo possa transitare allo stato di consumazione solo se entrambe le bacchette adiacenti sono contemporaneamente libere.

##### Strutture dati del Monitor
- `enum {THINKING, HUNGRY, EATING} state;` — vettore di stato dei filosofi.
- `condition self;` — variabili di condizione che permettono al filosofo \\(i\\) di sospendersi se affamato ma impossibilitato a reperire entrambe le bacchette.
- Relazione logica di transizione: il filosofo \\(i\\) può mangiare se e solo se:
  \\[\text{state}[(i + 4) \pmod 5] \neq \text{EATING} \quad \land \quad \text{state}[i] == \text{HUNGRY} \quad \land \quad \text{state}[(i + 1) \pmod 5] \neq \text{EATING}\\]
 

##### Codice del monitor `DiningPhilosophers`
```c
monitor DiningPhilosophers {
    enum {THINKING, HUNGRY, EATING} state;
    condition self;

    void pickup(int i) {
        state[i] = HUNGRY;
        test(i);
        if (state[i] != EATING)
            self[i].wait(); /* Sospensione del processo nel monitor */
    }

    void putdown(int i) {
        state[i] = THINKING;
        /* Verifica se i vicini possono mangiare adesso */
        test((i + 4) % 5);
        test((i + 1) % 5);
    }

    void test(int i) {
        if ((state[(i + 4) % 5] != EATING) &&
            (state[i] == HUNGRY) &&
            (state[(i + 1) % 5] != EATING)) {
            state[i] = EATING;
            self[i].signal(); /* Risveglia il filosofo i */
        }
    }

    initialization_code() {
        for (int i = 0; i < 5; i++)
            state[i] = THINKING;
    }
}
```


##### Protocollo di invocazione
Ogni filosofo \\(i\\) invoca le procedure del monitor secondo il seguente schema rigoroso:
```c
DiningPhilosophers.pickup(i);
/* mangia */
DiningPhilosophers.putdown(i);
```


##### Proprietà formali della soluzione a monitor
- **Assenza di stallo** (Deadlock-free): Due vicini non possono mangiare contemporaneamente e la transizione a `EATING` è vincolata al possesso atomico di entrambe le risorse.
- **Presenza di starvation**: L'algoritmo non impedisce l'attesa indefinita; una coppia di filosofi non adiacenti potrebbe alternarsi indefinitamente nel mangiare, condannando il filosofo intermedio alla fame perpetua.

---

## 7.2 Sincronizzazione all’interno del kernel (Synchronization within the Kernel)

I meccanismi di sincronizzazione interna del kernel operano a basso livello per proteggere le strutture dati critiche da accessi concorrenti dovuti a prelazione o multiprocessamento.

---

### 7.2.1 Sincronizzazione in Windows (Synchronization in Windows)

Il kernel di Windows è progettato per ambienti multithread su architetture a singolo processore e **multiprocessamento simmetrico** (Symmetric Multiprocessing, SMP).

#### Architettura monoprocessore vs. multiprocessore
- **Sistemi monoprocessore**: Il kernel maschera le interruzioni (**maschere di interruzione**, interrupt masks) per tutti gli handler che potrebbero accedere alla medesima risorsa globale, garantendo l'esecuzione non prelazionabile della sezione critica.
- **Sistemi multiprocessore**: L'accesso alle risorse globali viene protetto tramite **semafori ad attesa attiva** (spinlocks). Per minimizzare l'overhead di contesa sui bus di memoria, il kernel adopera gli spinlock unicamente per proteggere segmenti di codice estremamente brevi. Inoltre, per impedire costosi blocchi a catena, il thread che detiene uno spinlock non può mai essere sottoposto a **prelazione** (preemption).

#### Oggetti dispatcher (Dispatcher Objects) a livello utente e kernel
Al di fuori del nucleo strettamente spinlock-based, il sistema offre gli **oggetti dispatcher** (dispatcher objects). Questi oggetti consentono la sincronizzazione di thread e processi sia in modalità kernel sia nello spazio utente, e comprendono: **mutex**, **semafori**, **eventi** (events) e **timer**.

1. **Stato degli oggetti dispatcher**:
   - **Stato segnalato** (signaled state): La risorsa o lock è libera e disponibile; il thread che ne tenta l'acquisizione non si blocca.
   - **Stato non segnalato** (nonsignaled state): La risorsa è occupata o l'evento non si è verificato; il thread che tenta l'acquisizione viene sospeso e posto in coda d'attesa.

```
           +---------------------------------------------+
           |                                             |
           v                                             | il thread rilascia
     [ NON SEGNALATO ]                                   | il lock mutex
     (nonsignaled)                                       |
           |                                             |
           | il thread acquisisce                        |
           | il lock mutex                               v
           +-------------------------------------> [ SEGNALATO ]
                                                   (signaled)
```


2. **Tipologie specializzate**:
   - **Eventi** (Events): Funzionano in modo analogo alle variabili di condizione, segnalando il verificarsi di un evento a uno o più thread in attesa.
   - **Timer**: Notificano uno o più thread allo scadere di un determinato intervallo temporale.

---

### 7.2.2 Sincronizzazione dei processi in Linux (Linux Synchronization)

Prima della versione 2.6, Linux adottava un kernel interamente **senza prelazione** (non-preemptive), dove le sezioni critiche brevi venivano implementate semplicemente disabilitando le interruzioni. A partire dalla versione 2.6, il kernel di Linux è divenuto **compiutamente soggetto a prelazione** (fully preemptive).

#### Strumenti forniti da Linux
1. **Interi atomici** (Atomic Integers): Meccanismo a bassissimo overhead implementato tramite il tipo opaco `atomic_t`, che esegue istruzioni aritmetiche atomiche a livello hardware senza fare ricorso a lock:

```c
atomic_t counter;
int value;

atomic_set(&counter, 5);      /* counter = 5 */
atomic_add(10, &counter);     /* counter = counter + 10 (15) */
atomic_sub(4, &counter);      /* counter = counter - 4 (11) */
atomic_inc(&counter);         /* counter = counter + 1 (12) */
value = atomic_read(&counter);/* value = 12 */
```


2. **Spinlock e Semafóro/Mutex**:
   - Gli **spinlock** proteggono sezioni critiche corte in macchine SMP.
   - I **semafori** e i lock **mutex** vengono impiegati quando la sezione critica richiede un tempo prolungato o comporta operazioni bloccanti (sonno del processo).
   - Vengono fornite versioni dedicate per **lettori-scrittori** sia per gli spinlock sia per i semafori.

3. **Gestione su macchine monoprocessore**:
   Su sistemi a singola CPU, gli spinlock sono inefficienti e vengono sostituiti dall'abilitazione e disabilitazione esplicita della prelazione del kernel mediante le funzioni primitive `preempt_disable()` e `preempt_enable()`. 
   All'interno della struttura `thread_info` di ogni task è presente la variabile intera `preempt_count`:
   - All'acquisizione di un lock, `preempt_count` viene incrementato.
   - Al rilascio, viene decrementato.
   - Se \\(\text{preempt\_count} > 0\\), la prelazione nel kernel è considerata insicura ed è inibita. Solo quando \\(\text{preempt\_count} == 0\\) il kernel può essere interrotto.

---

### Tabella comparativa: Meccanismi di Sincronizzazione nel Kernel (Windows vs. Linux)

| Proprietà | Microsoft Windows | GNU/Linux |
| :--- | :--- | :--- |
| **Architettura Monoprocessore** | Mascheramento delle interruzioni (interrupt masks). | Abilitazione/disabilitazione della prelazione (`preempt_disable/enable`). |
| **Sezioni critiche brevi (SMP)** | Spinlock (thread non prelazionabile durante il lock). | Spinlock (e varianti reader-writer spinlock). |
| **Sezioni critiche lunghe / bloccanti** | Oggetti dispatcher (Mutex, Semafori). | Semafori del kernel e Lock Mutex. |
| **Operazioni matematiche veloci** | Primitivi di interblocco hardware [NOTA: integrate nell'architettura Windows]. | Interi atomici mediante tipo opaco `atomic_t`. |
| **Meccanismi a livello utente/sistema** | Oggetti dispatcher con stati *signaled* / *nonsignaled*. | Trasferiti su costrutti standard di libreria (Pthreads/POSIX). |

---

## 7.3 Sincronizzazione POSIX (POSIX Synchronization)

L'API POSIX (Portable Operating System Interface) definisce uno standard indipendente dal kernel dedicato ai programmatori a livello utente, ampiamente diffuso nei sistemi UNIX, Linux e macOS.

---

### 7.3.1 Lock mutex POSIX (POSIX Mutex Locks)

Rappresentano la tecnologia standard a livello utente per garantire la mutua esclusione.
- Tipo di dato: `pthread_mutex_t`.
- Creazione e inizializzazione: `pthread_mutex_init(&mutex, NULL);` (con attributi di default specificati da `NULL`).
- Acquisizione e rilascio:
```c
#include <pthread.h>

pthread_mutex_t mutex;
pthread_mutex_init(&mutex, NULL);

/* Acquisizione del lock */
pthread_mutex_lock(&mutex);

/* --- SEZIONE CRITICA --- */

/* Rilascio del lock */
pthread_mutex_unlock(&mutex);
```


Tutte le primitive restituiscono 0 in caso di completamento favorevole, oppure un codice di errore numerico diverso da 0 in caso di anomalia.

---

### 7.3.2 Semafori POSIX (POSIX Semaphores)

I semafori appartengono all'estensione real-time POSIX SEM e comprendono due varianti strutturali: con nome e senza nome.

#### 7.3.2.1 Semafori POSIX con nome (POSIX Named Semaphores)
I semafori con nome hanno un identificatore associato nel filesystem che consente a **processi non correlati** (unrelated processes) di condividere il medesimo sincronizzatore senza condividere memoria logica comune.

```c
#include <semaphore.h>
#include <fcntl.h>

sem_t *sem;

/* Creazione e inizializzazione del semaforo con nome a 1 */
sem = sem_open("SEM", O_CREAT, 0666, 1);

/* Sezione critica */
sem_wait(sem);
/* --- SEZIONE CRITICA --- */
sem_post(sem);
```


#### 7.3.2.2 Semafori POSIX senza nome (POSIX Unnamed Semaphores)
I semafori anonimi vengono allocati direttamente in memoria. Se utilizzati tra thread del medesimo processo risiedono in variabili globali o nell'heap; se usati tra processi distinti, devono essere necessariamente allocati all'interno di una regione di memoria condivisa.

```c
#include <semaphore.h>

sem_t sem;

/* Inizializzazione: il secondo parametro indica se il semaforo è condiviso:
   0 = condiviso tra thread dello stesso processo
   1 = allocato in memoria condivisa tra processi distinti */
sem_init(&sem, 0, 1);

/* Gestione sezione critica */
sem_wait(&sem);
/* --- SEZIONE CRITICA --- */
sem_post(&sem);
```


---

### 7.3.3 Variabili condizionali POSIX (POSIX Condition Variables)

Poiché il linguaggio C non possiede un'astrazione linguistica di monitor, le variabili di condizione POSIX (`pthread_cond_t`) devono essere obbligatoriamente associate a un `pthread_mutex_t` che ne assicuri la mutua esclusione.

#### Inizializzazione ed esecuzione con predicato di attesa
L'attesa della condizione viene strutturata all'interno di un ciclo `while` per difendersi da risvegli spuri:

```c
pthread_mutex_t mutex;
pthread_cond_t  cond_var;

pthread_mutex_init(&mutex, NULL);
pthread_cond_init(&cond_var, NULL);

/* Thread che attende che la condizione (a == b) diventi vera */
pthread_mutex_lock(&mutex);
while (a != b) {
    pthread_cond_wait(&cond_var, &mutex);
}
pthread_mutex_unlock(&mutex);

/* Thread che modifica la condizione e invia il segnale */
pthread_mutex_lock(&mutex);
a = b;
pthread_cond_signal(&cond_var);
pthread_mutex_unlock(&mutex);
```


---

## 7.4 Sincronizzazione in Java (Java Synchronization)

La piattaforma Java integra il supporto alla sincronizzazione concorrente sin dalle prime versioni, espandendolo notevolmente con il package `java.util.concurrent`.

---

### 7.4.1 Monitor Java (Java Monitors)

In Java, a ogni singolo oggetto è associato un lock intrinseco implicito. Quando un metodo è dichiarato con la parola chiave `synchronized`, il thread chiamante deve acquisire la proprietà del lock prima di poterne eseguire il corpo.

#### Entry Set e Wait Set
La gestione interna dello stato dei thread concorrenti è suddivisa in due strutture fondamentali:
- **Insieme di ingresso** (**Entry Set**): Contiene i thread che tentano di accedere a un blocco o metodo sincronizzato il cui lock è correntemente posseduto da un altro thread; tali thread sono posti in attesa del lock.
- **Insieme di attesa** (**Wait Set**): Quando un thread che detiene il lock invoca `wait()`, esso rilascia automaticamente il lock dell'oggetto, passa allo stato bloccato e viene inserito nel wait set.

```
                +-------------------+
                |     ENTRY SET     |
  Thread ------>| [T1] [T2] [T3]... |--------+
                +-------------------+        |
                                             v
                                     ( Lock Oggetto )
                                     [  Proprietario  ]
                                             |
                            chiama wait()    | chiama notify()
                                             v
                                    +-------------------+
                                    |     WAIT SET      |
                                    | [Ta] [Tb] [Tc]... |
                                    +-------------------+
```


#### Risveglio tramite `notify()`
Quando un thread invoca `notify()`:
1. Viene selezionato un thread arbitrario \\(T\\) dal wait set.
2. \\(T\\) viene rimosso dal wait set e trasferito nell'entry set.
3. Lo stato di \\(T\\) passa da bloccato a pronto (runnable).
4. \\(T\\) può competere nuovamente per riacquisire il lock e rivalutare la condizione che ne aveva provocato la sospensione.

#### Esempio: Buffer limitato con Monitor Java
```java
public class BoundedBuffer<E> {
    private static final int BUFFER_SIZE = 5;
    private int count, in, out;
    private E[] buffer;

    public BoundedBuffer() {
        count = 0;
        in = 0;
        out = 0;
        buffer = (E[]) new Object[BUFFER_SIZE];
    }

    public synchronized void insert(E item) {
        while (count == BUFFER_SIZE) {
            try {
                wait();
            } catch (InterruptedException ie) { }
        }
        buffer[in] = item;
        in = (in + 1) % BUFFER_SIZE;
        count++;
        notify();
    }

    public synchronized E remove() {
        E item;
        while (count == 0) {
            try {
                wait();
            } catch (InterruptedException ie) { }
        }
        item = buffer[out];
        out = (out + 1) % BUFFER_SIZE;
        count--;
        notify();
        return item;
    }
}
```


---

### 7.4.2 Lock rientranti (Reentrant Locks)

Introdotti a partire da Java 1.5, i **lock rientranti** (`ReentrantLock`) offrono un controllo esplicito analogo ai lock mutex POSIX. Un thread può riacquisire lo stesso lock più volte senza bloccarsi su se stesso. 
La sintassi prevede l'uso mandatorio del blocco `try ... finally`:

```java
Lock key = new ReentrantLock();
key.lock();
try {
    /* --- SEZIONE CRITICA --- */
} finally {
    key.unlock(); /* Rilascio garantito anche in presenza di eccezioni */
}
```


Se l'accesso è prevalentemente in sola lettura, l'API mette a disposizione `ReentrantReadWriteLock`, che permette accessi multipli concorrenti ai lettori e mutua esclusione stretta al singolo scrittore.

---

### 7.4.3 Semafori Java (Semaphores)

L'API `java.util.concurrent` fornisce un'implementazione esplicita di semafori contatori:
- Costruttore: `Semaphore sem = new Semaphore(permits);`.
- Acquisizione del permesso: `sem.acquire();` [NOTA: gestisce `InterruptedException`].
- Rilascio del permesso: `sem.release();`.

---

### 7.4.4 Variabili condizionali Java (Condition Variables)

Le variabili condizionali esplicite (`Condition`) sono create a partire da un `ReentrantLock` tramite il metodo factory `lock.newCondition()`. Sostituiscono i metodi classici `wait()` e `notify()` con `await()` e `signal()`.

#### Esempio: Regolazione dell'ordine di esecuzione tra thread
```java
Lock lock = new ReentrantLock();
Condition[] condVars = new Condition;

for (int i = 0; i < 5; i++)
    condVars[i] = lock.newCondition();

public void doWork(int threadNumber) {
    lock.lock();
    try {
        /* Se non è il mio turno, attendo sulla mia condition variable */
        if (threadNumber != turn)
            condVars[threadNumber].await();

        /* ... esecuzione del lavoro ... */

        /* Passaggio del turno al thread successivo */
        turn = (turn + 1) % 5;
        condVars[turn].signal();
    } catch (InterruptedException ie) {
    } finally {
        lock.unlock();
    }
}
```


---

## 7.5 Approcci alternativi (Alternative Approaches)

Con la generalizzazione delle architetture hardware multicore, la progettazione di algoritmi concorrenti esenti da deadlock e race condition mediante semafori o monitor tradizionali è diventata complessa ed esposta a errori. Il testo analizza tre approcci innovativi.

---

### 7.5.1 Memoria transazionale (Transactional Memory)

Derivata dalla teoria delle basi di dati, una **transazione di memoria** (memory transaction) è una sequenza atomica di operazioni di lettura e scrittura in memoria. La sequenza si conclude con successo (commit) se non vi sono interferenze; in caso di conflitto concorrente, le operazioni effettuate vengono annullate (abort / rollback) e la transazione viene ripetuta.

Il programmatore delimita la sezione critica con blocchi atomici dichiarativi:
```c
void update() {
    atomic {
        /* modifica dei dati condivisi eseguita atomicamente */
    }
}
```


#### STM vs. HTM
- **Memoria transazionale software** (Software Transactional Memory, STM): Implementata interamente dal compilatore e dal runtime di supporto senza richiedere hardware dedicato. Il compilatore inietta codice strumentale all'interno delle transazioni per validare gli accessi e impostare lock interni. Comporta un **overhead prestazionale** non trascurabile.
- **Memoria transazionale hardware** (Hardware Transactional Memory, HTM): Impiega le memorie cache dei processori e i protocolli di coerenza della cache multicore per tracciare e validare atomicamente gli accessi. Ha un overhead estremamente basso, ma richiede modifiche all'architettura fisica delle cache e ai protocolli di bus.

---

### 7.5.2 OpenMP

OpenMP è un framework composto da un insieme di direttive del compilatore e API per linguaggi procedurali (C, C++, Fortran) operanti in ambienti a **memoria condivisa** (shared memory).
- Il modello si basa sul **threading implicito**: lo sviluppatore non crea né distrugge i thread, ma definisce regioni parallele che la libreria di runtime mappa automaticamente sui core disponibili.
- La mutua esclusione sulle sezioni critiche viene gestita dichiarando la direttiva `#pragma omp critical`:

```c
void update(int value) {
    #pragma omp critical
    {
        count += value;
    }
}
```

Il codice incluso nel blocco viene eseguito atomicamente escludendo esecuzioni parallele concorrenti sullo stesso dato.

---

### 7.5.3 Linguaggi di programmazione funzionale (Functional Programming Languages)

I linguaggi funzionali (come Erlang e Scala) adottano un paradigma radicalmente divergente rispetto ai linguaggi imperativi, fondato sull'**assenza di stato mutabile**:
- Le variabili sono **immutabili** (immutable): una volta legate a un valore, non possono subire modifiche di stato.
- **Immunità strutturale**: Poiché la race condition presuppone la combinazione di memoria condivisa e almeno un'operazione di scrittura mutabile, l'immutabilità elimina nativamente la quasi totalità dei problemi di concorrenza, sezioni critiche e stalli.

---

## 7.6 Sommario (Summary)

1. I problemi classici di coordinamento (Buffer limitato, Lettori-Scrittori, Cinque filosofi) permettono di validare gli schemi di sincronizzazione.
2. Nelle soluzioni reali, i semafori contatori regolano le risorse contabili, mentre i lock mutex gestiscono l'accesso esclusivo.
3. I kernel reali impiegano gerarchie di primitive: Windows usa maschere di interrupt su uniprocessore, spinlock su multiprocessore e dispatcher objects a livello utente/sistema; Linux impiega interi atomici, spinlock, prelazione disabilitabile con `preempt_count` e mutex/semafori bloccanti.
4. Gli standard POSIX e Java forniscono API per mutex, semafori e condition variables.
5. I paradigmi moderni mirano a ridurre l'onere per lo sviluppatore tramite memoria transazionale (STM/HTM), librerie a parallelismo implicito (OpenMP) e paradigmi funzionali immutabili.

---

## A) Concetti chiave (Key Concepts)

1. **Buffer limitato**: coordinazione simmetrica produttore-consumatore su buffer finito protetta da semafori (`mutex`, `empty`, `full`).
2. **Prima variante lettori-scrittori**: priorità ai lettori con rischio di starvation dello scrittore.
3. **Seconda variante lettori-scrittori**: priorità agli scrittori pronti per evitare la starvation, con potenziale starvation dei lettori.
4. **Problema dei cinque filosofi**: modello canonico per la contesa di risorse condivise multiple, vulnerabile a deadlock se affrontato con semafori naif.
5. **Monitor dei filosofi**: costrutto che previene il deadlock imponendo l'acquisizione congiunta di entrambe le bacchette mediante condition variables.
6. **Spinlock nel kernel**: attesa attiva senza prelazione impiegata sia in Windows che in Linux per sezioni critiche brevissime su architetture SMP.
7. **Oggetti dispatcher di Windows**: entità kernel con stati *signaled* e *nonsignaled* per la sincronizzazione utente e di sistema.
8. **Interi atomici (`atomic_t`) in Linux**: manipolazioni matematiche a basso livello senza lock tramite istruzioni hardware indivisibili.
9. **`preempt_count` di Linux**: contatore per-task che inibisce la prelazione del kernel su monoprocessore quando vengono acquisiti lock.
10. **Semafori POSIX con e senza nome**: i primi condividono un descrittore filesystem per processi slegati, i secondi operano in memoria locale o condivisa.
11. **Monitor Java e insiemi di attesa**: architettura basata su *entry set* per la contesa del lock e *wait set* per i thread sospesi con `wait()`.
12. **Lock rientranti (`ReentrantLock`)**: locking esplicito in Java con blocco obbligatorio `try ... finally` per garantire la liveness.
13. **Memoria transazionale (STM / HTM)**: esecuzione dichiarativa di transazioni atomiche in memoria con rollback automatico in caso di conflitto.
14. **Sezioni critiche OpenMP**: approccio a parallelismo implicito governato dalla direttiva del compilatore `#pragma omp critical`.
15. **Immutabilità funzionale**: approccio architetturale stateless che elimina alla radice corse critiche e stalli.

---

## B) Collegamenti con altri argomenti del corso

- **Capitolo 6 (Strumenti di sincronizzazione / Synchronization Tools)**: Il Capitolo 7 rappresenta la diretta istanziazione pratica delle primitive teoriche (semafori, mutex lock, monitor, operazioni hardware atomiche come CAS) definite nel Capitolo 6.
- **Capitolo 8 (Stallo dei processi / Deadlocks)**: I problemi qui esaminati (in particolare il deadlock nel problema dei filosofi e l'inversione di acquisizione lock nel buffer limitato) introducono le 4 condizioni necessarie di Coffman e i metodi formali di prevenzione ed evitamento dello stallo trattati nel Capitolo 8.
- **Capitolo 4 (Thread e concorrenza / Threads & Concurrency)**: Il threading implicito, le API Pthreads/POSIX, le librerie Java Threads e le direttive OpenMP derivano dai concetti architetturali di schedulazione e allocazione di thread introdotti nel Capitolo 4.

---

## C) Possibili domande d'esame

### Domande teoriche
1. Si analizzi la prima e la seconda variante del problema dei lettori-scrittori, discutendo le strutture dati semaforiche impiegate e il rispettivo trade-off tra throughput e rischio di starvation.
2. Si illustri la soluzione al problema dei cinque filosofi basata su monitor, dimostrando formalmente perché essa garantisce l'assenza di deadlock e discutendo se e come previene la starvation.
3. Quali differenze architetturali intercorrono tra la gestione della sincronizzazione del kernel in Windows e in Linux su piattaforme uniprocessore rispetto ad architetture SMP?
4. Si descriva la differenza operativa e applicativa tra semafori POSIX con nome (*named*) e senza nome (*unnamed*), specificando le modalità di allocazione e le relative system call.
5. Si spieghi il funzionamento del monitor Java evidenziando il ruolo di *entry set*, *wait set*, e le transizioni di stato di un thread a seguito dell'invocazione dei metodi `wait()`, `notify()` e `notifyAll()`.

### Esercizi tipo (senza soluzione)
1. **Esercizio sul Buffer Limitato con Mutex**: Modificare lo pseudocodice classico del problema produttore-consumatore a buffer limitato sostituendo il semaforo binario `mutex` con un lock mutex POSIX (`pthread_mutex_t`), mantenendo i semafori contatori `empty` e `full`. Mostrare come gestire correttamente l'uscita in caso di errore.
2. **Esercizio di Tracciamento su Interi Atomici in Linux**: Dato un intero atomico `val` inizializzato a 10 tramite `atomic_set(&val, 10)`, si determini il valore scalare finale restituito da `atomic_read(&val)` al termine della seguente sequenza di operazioni sequenziali:
   ```c
   atomic_sub(8, &val);
   atomic_inc(&val);
   atomic_inc(&val);
   atomic_add(6, &val);
   atomic_sub(3, &val);
   ```
  
3. **Esercizio di Progettazione Concorrente**: Progettare uno schema di monitor in pseudocodice per una variante del problema dei filosofi in cui sia consentito a un massimo di 4 filosofi sedersi contemporaneamente al tavolo, dimostrando come tale vincolo numerico prevenga la condizione di attesa circolare.

