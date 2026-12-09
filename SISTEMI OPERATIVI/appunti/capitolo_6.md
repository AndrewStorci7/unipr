# Capitolo 6: Strumenti di Sincronizzazione (Synchronization Tools)

---

## 6.1 Introduzione (Background)

### Contesto e Obiettivi
Nei sistemi operativi moderni, i processi possono essere eseguiti in modo concorrente (tramite intercalamento rapido sulla CPU da parte dello scheduler) oppure in parallelo (su architetture multicore). Quando si ha a che fare con **processi cooperanti** (cooperating processes) che condividono direttamente uno spazio logico di indirizzamento (codice e dati) o risorse di memoria, l'accesso concorrente e non controllato a tali dati può determinare stati di incoerenza.

Lo scopo fondamentale degli strumenti di sincronizzazione è garantire un'ordinata esecuzione dei processi cooperanti, preservando l'integrità e la coerenza dei dati condivisi.

### L'Esempio del Buffer Limitato e la Corsa Critica
Nel problema classico del **produttore/consumatore con buffer limitato** (bounded-buffer problem), una zona di memoria condivisa di capacità fissa \\(BUFFER\_SIZE\\) consente al processo produttore di inserire elementi e al consumatore di prelevarli. Per consentire l'utilizzo di tutte le locazioni del buffer contemporaneamente, viene introdotta una variabile intera condivisa `contatore` (`counter`), inizializzata a 0, che tiene traccia del numero esatto di elementi presenti:

```c
// Processo Produttore
while (true) {
    /* produce un elemento in next_produced */
    while (contatore == BUFFER_SIZE)
        ; /* attesa attiva: buffer pieno */
    buffer[in] = next_produced;
    in = (in + 1) % BUFFER_SIZE;
    contatore++;
}

// Processo Consumatore
while (true) {
    while (contatore == 0)
        ; /* attesa attiva: buffer vuoto */
    next_consumed = buffer[out];
    out = (out + 1) % BUFFER_SIZE;
    contatore--;
    /* consuma l'elemento in next_consumed */
}
```

A livello di linguaggio macchina, le operazioni di incremento e decremento non sono atomiche, ma si articolano in tre istruzioni distinte di basso livello che coinvolgono registri locali della CPU:

*   Per `contatore++`:
    1. \\(registro_1 := \text{contatore}\\)
    2. \\(registro_1 := registro_1 + 1\\)
    3. \\(\text{contatore} := registro_1\\)
*   Per `contatore--`:
    1. \\(registro_2 := \text{contatore}\\)
    2. \\(registro_2 := registro_2 - 1\\)
    3. \\(\text{contatore} := registro_2\\)

Se si verifica un'interruzione di clock o un cambio di contesto durante l'esecuzione di queste sequenze, le istruzioni elementari possono intercalarsi (**interleaving**) in maniera arbitraria. 

**Esempio di sequenza intercalata con valore iniziale \\(\text{contatore} = 5\\):**
*   \\(T_0\\): Produttore esegue \\(registro_1 := \text{contatore}\\) (\\(registro_1 = 5\\))
*   \\(T_1\\): Produttore esegue \\(registro_1 := registro_1 + 1\\) (\\(registro_1 = 6\\))
*   \\(T_2\\): Consumatore esegue \\(registro_2 := \text{contatore}\\) (\\(registro_2 = 5\\))
*   \\(T_3\\): Consumatore esegue \\(registro_2 := registro_2 - 1\\) (\\(registro_2 = 4\\))
*   \\(T_4\\): Produttore esegue \\(\text{contatore} := registro_1\\) (\\(\text{contatore} = 6\\))
*   \\(T_5\\): Consumatore esegue \\(\text{contatore} := registro_2\\) (\\(\text{contatore} = 4\\))

Al termine, la variabile `contatore` assume il valore incoerente \\(4\\) (oppure \\(6\\), se si scambia l'ordine tra \\(T_4\\) e \\(T_5\\)), pur essendo stati prodotti e consumati pari quantità di elementi (il valore corretto dovrebbe rimanere \\(5\\)).

### Definizione Formale di Corsa Critica
Tale fenomeno prende il nome di **corsa critica** o **condizione di corsa** (race condition): una situazione in cui più processi o thread accedono e manipolano contemporaneamente gli stessi dati e l'esito finale dell'elaborazione dipende dall'ordine specifico con cui si verificano i singoli accessi.

---

## 6.2 Problema della Sezione Critica (The Critical-Section Problem)

### Struttura del Codice di un Processo
Dato un sistema costituito da \\(n\\) processi \\(\{P_0, P_1, \dots, P_{n-1}\}\\), ciascuno di essi contiene una porzione di codice denominata **sezione critica** o **regione critica** (critical section), in cui il processo accede a variabili condivise, aggiorna tabelle o scrive su file condivisi.

La struttura di un generico processo concorrente deve essere suddivisa in quattro sezioni:
1.  **Sezione d'ingresso** (entry section): blocco di codice in cui il processo richiede formalmente l'autorizzazione a entrare nella propria sezione critica.
2.  **Sezione critica** (critical section): segmento contenente le operazioni sulle risorse condivise, la cui esecuzione deve essere mutuamente esclusiva.
3.  **Sezione d'uscita** (exit section): blocco di codice successivo alla sezione critica, deputato al rilascio dell'accesso e alla notifica ad altri processi in attesa.
4.  **Sezione non critica** (remainder section): la restante porzione di codice del processo, in cui non vengono manipolate risorse condivise in conflitto.

```c
while (true) {
    /* SEZIONE D'INGRESSO */
        /* sezione critica */
    /* SEZIONE D'USCITA */
        /* sezione non critica */
}
```

### I Tre Requisiti Fondamentali
Qualsiasi soluzione valida al problema della sezione critica deve soddisfare simultaneamente i seguenti tre requisiti:

1.  **Mutua esclusione** (mutual exclusion): Se un processo \\(P_i\\) è in esecuzione nella propria sezione critica, nessun altro processo può trovarsi contemporaneamente all'interno della propria sezione critica.
2.  **Progresso** (progress): Se nessun processo si trova nella propria sezione critica e vi sono processi che richiedono di entrarvi, solo i processi che non si trovano nella loro sezione non critica possono partecipare alla decisione su chi debba entrare per primo; inoltre, tale decisione non può essere rimandata indefinitamente.
3.  **Attesa limitata** (bounded waiting): Dal momento in cui un processo \\(P_i\\) ha avanzato la richiesta di entrare nella propria sezione critica, deve esistere un limite prefissato (un tetto massimo) al numero di volte in cui è consentito ad altri processi di entrare nelle rispettive sezioni critiche prima che la richiesta di \\(P_i\\) sia soddisfatta, scongiurando l'**attesa indefinita** (starvation).

### Gestione delle Sezioni Critiche all'Interno del Kernel
Anche le strutture dati interne del sistema operativo (es. liste dei processi, allocazione della memoria, tabelle di I/O) sono suscettibili di corse critiche. I kernel moderni adottano due strategie generali:

*   **Kernel senza diritto di prelazione** (nonpreemptive kernel): un processo in modalità kernel non può subire prelazione; continua a essere eseguito finché non abbandona la modalità kernel, termina o si blocca volontariamente per I/O. 
    *   *Vantaggi*: architettura intrinsecamente immune da corse critiche sulle strutture dati interne del kernel.
    *   *Svantaggi*: scarse prestazioni ed inadeguatezza per sistemi in tempo reale (real-time).
*   **Kernel con diritto di prelazione** (preemptive kernel): consente la prelazione di processi attivi in modalità kernel a favore di task con priorità maggiore.
    *   *Vantaggi*: reattività superiore e supporto indispensabile per elaborazioni real-time.
    *   *Svantaggi*: richiede la progettazione rigorosa di meccanismi di sincronizzazione per proteggere tutte le strutture dati condivise del kernel.

---

## 6.3 Soluzione di Peterson (Peterson's Solution)

### Funzionamento e Pseudocodice
La **soluzione di Peterson** è una classica soluzione software al problema della sezione critica progettata per due processi, \\(P_0\\) e \\(P_1\\) (con \\(j = 1 - i\\)). I due processi condividono due variabili di memoria:

```c
int turn;           // Indica a chi spetta il turno di ingresso
boolean flag;    // flag[i] == true indica che P_i è pronto ad entrare
```

Inizialmente, `flag = flag = false` e il valore di `turn` può essere arbitrariamente 0 o 1.

La struttura per il generico processo \\(P_i\\) è la seguente:

```c
while (true) {
    flag[i] = true;
    turn = j;
    while (flag[j] && turn == j)
        ; /* attesa attiva (busy waiting) */

    /* SEZIONE CRITICA */

    flag[i] = false;

    /* SEZIONE NON CRITICA */
}
```

### Dimostrazione dei Tre Requisiti
*   **Mutua Esclusione**: Affinché entrambi i processi \\(P_0\\) e \\(P_1\\) si trovino contemporaneamente nella sezione critica, le condizioni d'uscita dai rispettivi cicli `while` dovrebbero essere state vere nello stesso istante. Ciò richiederebbe che `flag == true` e `flag == true`, ma contemporaneamente `turn == 0` (per consentire l'ingresso a \\(P_0\\)) e `turn == 1` (per consentire l'ingresso a \\(P_1\\)). Poiché `turn` è una variabile scalare e memorizza un solo valore alla volta (l'ultimo assegnamento sovrascrive il precedente), uno solo dei due processi può superare il controllo.
*   **Progresso**: Se \\(P_j\\) non intende entrare nella sezione critica, allora `flag[j] == false`, e \\(P_i\\) supera immediatamente il ciclo `while`. Se entrambi i processi tentano l'accesso contemporaneamente, `turn` varrà definitivamente 0 o 1; il processo corrispondente a `turn` entrerà nella sezione critica senza che la decisione sia rimandata indefinitamente.
*   **Attesa Limitata**: Quando \\(P_j\\) esce dalla sezione critica, imposta `flag[j] = false`, consentendo a \\(P_i\\) di entrare. Qualora \\(P_j\\) tenti subito di rientrare, imposterà `flag[j] = true` ma dovrà obbligatoriamente assegnare `turn = i`. Poiché \\(P_i\\) non modifica `turn` durante la sua attesa nel ciclo `while`, \\(P_i\\) ha la certezza di entrare nella sezione critica dopo al più un solo ingresso di \\(P_j\\).

### Limiti sulle Architetture Moderne
Sui moderni elaboratori, la soluzione di Peterson **non garantisce il corretto funzionamento** a livello hardware. I processori multicore e i compilatori ottimizzanti eseguono frequentemente il **riordino delle istruzioni** (instruction reordering) in assenza di dipendenze dirette tra dati. 

Se nella sezione d'ingresso l'assegnamento `turn = j` viene eseguito prima di `flag[i] = true`, entrambi i thread possono vedere `flag[j] == false` ed entrare simultaneamente nelle loro sezioni critiche, violando la mutua esclusione.

---

## 6.4 Supporto Hardware per la Sincronizzazione (Hardware Support for Synchronization)

### 6.4.1 Barriere di Memoria (Memory Barriers)
I sistemi moderni definiscono garanzie sull'accesso alla memoria attraverso il **modello di memoria** (memory model):
*   **Fortemente ordinato** (strongly ordered): una modifica alla memoria effettuata da un processore è immediatamente visibile a tutti gli altri.
*   **Debolmente ordinato** (weakly ordered): le modifiche alla memoria su un processore non sono immediatamente visibili agli altri processori.

Per imporre l'ordine corretto, l'architettura fornisce istruzioni speciali dette **barriere di memoria** o **recinti di memoria** (memory barriers / memory fences):
*   **Funzionamento**: Quando viene eseguita una `memory_barrier()`, il sistema hardware garantisce che tutte le operazioni precedenti di lettura e scrittura (`load` e `store`) siano completate e propagate prima che qualsiasi istruzione successiva venga avviata.
*   **Esempio di sincronizzazione**:
    ```c
    // Thread 1
    while (!flag)
        memory_barrier();
    print x;

    // Thread 2
    x = 100;
    memory_barrier();
    flag = true;
    ```
    L'inserimento della barriera impedisce che la scrittura su `flag` diventi visibile prima di quella su `x`.

### 6.4.2 Istruzioni Hardware Atomiche
Le architetture mettono a disposizione istruzioni macchina eseguite in modo **atomico** (atomicamente, come unità indivisibile non interrompibile).

#### 1. Istruzione `test_and_set()`
Legge e restituisce il valore corrente di una variabile booleana e contestualmente la imposta a `true`:

```c
boolean test_and_set(boolean *obiettivo) {
    boolean valore = *obiettivo;
    *obiettivo = true;
    return valore;
}
```

*Implementazione della Mutua Esclusione:*
```c
// Variabile globale condivisa
boolean lock = false;

do {
    while (test_and_set(&lock))
        ; /* attesa attiva */

    /* SEZIONE CRITICA */

    lock = false;

    /* SEZIONE NON CRITICA */
} while (true);
```
*Criticità*: Soddisfa la mutua esclusione e il progresso, ma **non garantisce l'attesa limitata** (un processo potrebbe ciclare indefinitamente).

#### 2. Istruzione `compare_and_swap()` (CAS)
Istruzione a tre operandi che aggiorna la variabile puntata solo se il valore corrente coincide con il valore atteso; in ogni caso, restituisce il valore originale:

```c
int compare_and_swap(int *value, int expected, int new_value) {
    int temp = *value;
    if (*value == expected)
        *value = new_value;
    return temp;
}
```

*Implementazione della Mutua Esclusione Semplice:*
```c
// Variabile globale condivisa
int lock = 0;

while (true) {
    while (compare_and_swap(&lock, 0, 1) != 0)
        ; /* attesa attiva */

    /* SEZIONE CRITICA */

    lock = 0;

    /* SEZIONE NON CRITICA */
}
```
Su architetture Intel x86, l'atomicità di questa operazione a livello bus è garantita dall'istruzione assembly `lock cmpxchg`.

#### 3. Algoritmo di Mutua Esclusione con Attesa Limitata mediante CAS
Per soddisfare tutti e tre i requisiti (mutua esclusione, progresso e attesa limitata entro \\(n - 1\\) turni), si utilizzano le seguenti strutture dati condivise:

```c
boolean waiting[n]; // Inizializzato a false per tutti gli elementi
boolean lock;       // Inizializzato a 0 (false)
```

Struttura del processo \\(P_i\\):

```c
while (true) {
    waiting[i] = true;
    key = 1;
    while (waiting[i] && key == 1)
        key = compare_and_swap(&lock, 0, 1);
    waiting[i] = false;

    /* SEZIONE CRITICA */

    j = (i + 1) % n;
    while ((j != i) && !waiting[j])
        j = (j + 1) % n;

    if (j == i)
        lock = 0;
    else
        waiting[j] = false;

    /* SEZIONE NON CRITICA */
}
```

*   **Verifica dell'Attesa Limitata**: All'uscita dalla sezione critica, il processo \\(P_i\\) esegue una scansione ciclica del vettore `waiting` a partire dall'indice \\((i + 1) \pmod n\\). Se trova un processo \\(P_j\\) con `waiting[j] == true`, gli cede direttamente il permesso di entrare azzerando `waiting[j]`, senza sbloccare `lock`. In questo modo nessun processo attende per più di \\(n - 1\\) turni.

### 6.4.3 Variabili Atomiche (Atomic Variables)
Una **variabile atomica** (atomic variable) garantisce operazioni indivisibili su tipi di dati base (come interi o booleani), risolvendo le corse critiche su singoli aggiornamenti (es. contatori o generatori di sequenze).

Spesso le funzioni atomiche sono realizzate tramite cicli su istruzioni `compare_and_swap()`:

```c
void increment(atomic_int *v) {
    int temp;
    do {
        temp = *v;
    } while (temp != compare_and_swap(v, temp, temp + 1));
}
```

*Limiti*: Le variabili atomiche non forniscono una soluzione generale per sezioni critiche complesse che coinvolgono vincoli interdipendenti su più variabili (come la condizione `contatore == BUFFER_SIZE` combinata con l'accesso all'array circolare nel buffer limitato).

---

## 6.5 Lock Mutex (Mutex Locks)

### Definizione e Funzionamento
Il **lock mutex** (abbreviazione di *mutual exclusion*) è uno strumento software di base fornito dai sistemi operativi per proteggere le regioni critiche e prevenire le corse critiche. 

La struttura dati include una variabile booleana `available`, il cui valore indica la disponibilità del lock. L'accesso avviene tramite due operazioni atomiche:

```c
acquire() {
    while (!available)
        ; /* attesa attiva */
    available = false;
}

release() {
    available = true;
}
```

### Spinlock e Attesa Attiva
L'implementazione elementare del lock mutex adotta l'**attesa attiva** (busy waiting): il processo cicla continuamente nella chiamata ad `acquire()` in attesa che il lock diventi disponibile. Questo tipo di lock è denominato **spinlock**.

*   **Svantaggi**: Spreco di cicli di CPU che potrebbero essere utilizzati da altri processi pronti in un sistema time-sharing multiprogrammato su un singolo core.
*   **Vantaggi**: Non richiede alcun **cambio di contesto** (context switch), operazione computazionalmente onerosa.

### Livelli di Contesa e Regola di Utilizzo degli Spinlock
Un lock è detto **non conteso** (uncontended) se è disponibile al momento della richiesta; è detto **conteso** (contended) se il thread deve bloccarsi/attendere. 

La sospensione di un thread richiede l'onere di due cambi di contesto completi:
1.  Passaggio del thread dallo stato di esecuzione allo stato di attesa.
2.  Ripristino del thread in esecuzione quando il lock torna disponibile.

**Regola empirica**: Nei sistemi multiprocessore, l'uso di uno spinlock è preferibile a un lock con sospensione se e solo se la durata prevista di mantenimento della sezione critica è inferiore al tempo necessario per effettuare **due cambi di contesto** (\\(T_{\text{lock}} < 2 \cdot T_{\text{context\_switch}}\\)).

---

## 6.6 Semafori (Semaphores)

### Definizione Formale
Un **semaforo** (semaphore) (`S`) è una variabile intera accessibile, a parte l'inizializzazione, esclusivamente tramite due operazioni atomiche standard: `wait()` e `signal()`.

*Definizione classica (con attesa attiva, introdotta da Dijkstra, originariamente denominate (`P`) da *proberen* e \\(V\\) da *verhogen*):*

```c
wait(S) {
    while (S <= 0)
        ; /* attesa attiva */
    S--;
}

signal(S) {
    S++;
}
```

Tutte le modifiche a (`S`), nonché la verifica \\((S \le 0)\\) all'interno di `wait()`, devono essere eseguite in modo indivisibile ed atomico.

### 6.6.1 Uso dei Semafori (Semaphore Usage)
Si distinguono due categorie principali di semafori:
1.  **Semaforo binario** (binary semaphore): può assumere esclusivamente i valori 0 e 1. Si comporta in modo analogo a un lock mutex e viene impiegato per garantire la mutua esclusione.
2.  **Semaforo contatore** (counting semaphore): può assumere valori interi non negativi senza limite superiore predefinito.
    *   *Gestione delle Risorse*: (`S`) viene inizializzato al numero totale di unità di risorsa disponibili. Ogni richiesta esegue `wait(S)`, decrementando il contatore; ogni rilascio esegue `signal(S)`, incrementandolo. Se \\(S = 0\\), le richieste successive si bloccano.
    *   *Sincronizzazione di Flussi*: Per imporre che un'istruzione \\(S_2\\) del processo \\(P_2\\) sia eseguita solo dopo l'istruzione \\(S_1\\) del processo \\(P_1\\), i processi condividono un semaforo `synch` inizializzato a 0:
        *   In \\(P_1\\): esegue \\(S_1\\); poi `signal(synch);`
        *   In \\(P_2\\): esegue `wait(synch);` poi \\(S_2\\);

### 6.6.2 Implementazione dei Semafori senza Attesa Attiva
Per eliminare l'attesa attiva dalle sezioni d'ingresso dei programmi utente, si associa a ciascun semaforo una coda d'attesa. Il processo che non trova risorse si auto-sospende:

```c
typedef struct {
    int value;
    struct process *list; // Coda dei processi bloccati sul semaforo
} semaphore;
```

#### Operazioni con Blocco e Risveglio
```c
void wait(semaphore *S) {
    S->value--;
    if (S->value < 0) {
        aggiungi questo processo a S->list;
        sleep(); // Sospende il processo corrente (stato WAITING)
    }
}

void signal(semaphore *S) {
    S->value++;
    if (S->value <= 0) {
        togli un processo P da S->list;
        wakeup(P); // Risveglia P ponendolo nello stato READY
    }
}
```

*   **Significato dei Valori Negativi**: A differenza della definizione classica, qui il contatore può assumere valori negativi. Se \\(S\text{->value} < 0\\), il suo valore assoluto \\(|S\text{->value}|\\) rappresenta esattamente il **numero di processi attualmente bloccati in attesa** nella coda `list`.
*   **Atomicità delle Primitive**: L'atomicità di `wait()` e `signal()` deve essere garantita. 
    *   Nei sistemi **monoprocessore**: disabilitando le interruzioni durante l'esecuzione delle primitive.
    *   Nei sistemi **multiprocessore/SMP**: disabilitare le interruzioni su tutti i core è complesso e degraderebbe le prestazioni; si ricorre pertanto a meccanismi hardware di lock come spinlock o CAS per proteggere l'accesso alle strutture interne del semaforo.

---

## 6.7 Monitor (Monitors)

### Motivazioni
Nonostante la loro efficacia, i semafori sono soggetti a gravi anomalie qualora i programmatori commettano errori nell'ordine delle chiamate:
*   Inversione di sequenza: eseguire `signal(mutex)` seguito da `wait(mutex)` viola la mutua esclusione.
*   Sostituzione scorretta: invocare `wait(mutex)` seguito da un altro `wait(mutex)` genera un blocco permanente (**deadlock**).
*   Omissione: dimenticare `wait()` o `signal()` porta a incoerenza dei dati o blocco indefinito.

I **monitor** nascono per integrare i meccanismi di sincronizzazione direttamente all'interno di costrutti linguistici ad alto livello.

### 6.7.1 Uso del Costrutto Monitor
Un **monitor** è un tipo di dato astratto (Abstract Data Type, ADT) che incapsula dati condivisi privati e un insieme di procedure accessibili dall'esterno. La caratteristica fondamentale del monitor è che **la mutua esclusione è implicita**: all'interno del monitor può essere attivo un solo processo alla volta.

```c
monitor nome_monitor {
    // Dichiarazioni di variabili condivise private

    void procedura_1(...) {
        ...
    }
    ...
    void procedura_n(...) {
        ...
    }

    codice_di_inizializzazione(...) {
        ...
    }
}
```

#### Variabili Condizione (Condition Variables)
Per coordinare l'esecuzione in base a condizioni arbitrarie, il monitor fornisce il tipo di dato `condition`:

```c
condition x, y;
```

Su una variabile condition sono ammesse unicamente due operazioni:
*   `x.wait()`: il processo chiamante viene immediatamente sospeso e inserito nella coda d'attesa associata alla condizione `x`. Il processo rilascia temporaneamente la mutua esclusione sul monitor.
*   `x.signal()`: riattiva esattamente un processo sospeso sulla condizione `x`. Se non vi sono processi in attesa su `x`, l'operazione non ha alcun effetto (non ha memoria, a differenza del `signal()` dei semafori).

#### Discipline di Segnalazione: Signal-and-Wait vs Signal-and-Continue
Se un thread (`P`) invoca `x.signal()`, risvegliando un thread (`Q`) sospeso su `x`, entrambi si troverebbero contemporaneamente all'interno del monitor, violando il vincolo di mutua esclusione. Esistono due approcci concettuali per risolvere il conflitto:

1.  **Segnalare e attendere** (signal-and-wait): (`P`) cede il monitor e attende che (`Q`) lasci il monitor o si sospenda su un'altra condizione (approccio introdotto da Hoare).
2.  **Segnalare e proseguire** (signal-and-continue): (`P`) continua l'esecuzione all'interno del monitor; (`Q`) attende che (`P`) lasci il monitor o si sospenda (approccio adottato da Mesa e Java).

### 6.7.2 Realizzazione di un Monitor per Mezzo di Semafori
L'implementazione classica secondo lo schema *signal-and-wait* impiega i seguenti semafori e contatori:
*   `semaphore mutex = 1`: garantisce la mutua esclusione per l'ingresso nel monitor.
*   `semaphore next = 0`: semaforo su cui si sospende il processo che esegue `signal()` per cedere il controllo al processo risvegliato.
*   `int next_count = 0`: conteggia i processi sospesi su `next`.

Ogni procedura esterna \\(F\\) viene strutturata nel modo seguente:

```c
wait(mutex);
    /* corpo della procedura F */
if (next_count > 0)
    signal(next);
else
    signal(mutex);
```

Per ogni variabile condizione `x`, si introducono:
*   `semaphore x_sem = 0;`
*   `int x_count = 0;`

Le operazioni `x.wait()` e `x.signal()` sono implementate come segue:

```c
void x.wait() {
    x_count++;
    if (next_count > 0)
        signal(next);
    else
        signal(mutex);
    wait(x_sem);
    x_count--;
}

void x.signal() {
    if (x_count > 0) {
        next_count++;
        signal(x_sem);
        wait(next);
        next_count--;
    }
}
```

### 6.7.3 Ripresa dei Processi all'Interno di un Monitor
Se più processi sono sospesi sulla medesima condizione `x`, l'ordine di risveglio predefinito è generalmente FCFS (First-Come, First-Served). Quando tale criterio non è idoneo, si utilizza il costrutto dell'**attesa condizionale** (conditional-wait):

```c
x.wait(c);
```

dove \\(c\\) è un'espressione intera che definisce un **numero di priorità** (priority number). All'invocazione di `x.signal()`, viene risvegliato il processo con il valore di priorità numerica minore.

#### Esempio: Monitor per l'Assegnazione di Risorse
Il monitor `assegnazione_risorse` alloca una risorsa al processo con la richiesta temporale più breve:

```c
monitor assegnazione_risorse {
    boolean occupato;
    condition x;

    void acquisizione(int tempo) {
        if (occupato)
            x.wait(tempo);
        occupato = true;
    }

    void rilascio() {
        occupato = false;
        x.signal();
    }

    codice_di_inizializzazione() {
        occupato = false;
    }
}
```

*Criticità nell'uso*: Il monitor non può impedire che un processo acceda alla risorsa senza chiamare `acquisizione()`, o dimentichi di chiamare `rilascio()`, o rilasci una risorsa mai acquisita. Tali garanzie richiedono meccanismi di protezione dell'accesso e sicurezza a livello di sistema operativo.

---

## 6.8 Liveness

### Definizione di Liveness
Il termine **liveness** definisce l'insieme di proprietà che un sistema deve garantire affinché i processi compiano effettivi progressi durante il proprio ciclo d'esecuzione. Una violazione di tali proprietà costituisce un **fallimento di liveness** (liveness failure), che compromette le prestazioni e la reattività del sistema (es. cicli infiniti, attesa attiva permanente).

### 6.8.1 Stallo (Deadlock)
Si ha uno **stallo** o **deadlock** quando due o più processi attendono indefinitamente il verificarsi di un evento (tipicamente il rilascio di una risorsa condivisa) che può essere causato unicamente da uno degli altri processi in attesa.

*Esempio con due processi e due semafori ((`S = 1`), (`Q = 1`)):*

```c
// Processo P_0          // Processo P_1
wait(S);                 wait(Q);
wait(Q);                 wait(S);
...                      ...
signal(S);               signal(Q);
signal(Q);               signal(S);
```

Se \\(P_0\\) esegue `wait(S)` e contemporaneamente \\(P_1\\) esegue `wait(Q)`, \\(P_0\\) si bloccherà all'invocazione di `wait(Q)` e \\(P_1\\) si bloccherà su `wait(S)`. Poiché nessuno dei due potrà mai raggiungere le rispettive istruzioni `signal()`, i processi restano in stallo permanente.

*Attesa indefinita (Starvation)*: Fenomeno strettamente connesso in cui un processo viene bloccato a tempo indeterminato nella coda di un semaforo, ad esempio se la politica di accodamento segue un criterio LIFO (Last-In, First-Out) anziché FIFO.

### 6.8.2 Inversione di Priorità (Priority Inversion)
L'**inversione di priorità** (priority inversion) si verifica quando l'accesso a dati o risorse protetti da lock provoca una situazione anomala in cui un task a priorità più alta viene indirettamente ritardato o prelazionato da un task a priorità inferiore.

*Scenario classico a tre processi ((`L < M < H`) in ordine di priorità):*
1.  Il processo a bassa priorità (`L`) acquisisce una risorsa protetta da semaforo/lock (`S`).
2.  Il processo ad alta priorità (`H`) diventa pronto e richiede la risorsa (`S`); trovandola occupata, (`H`) si blocca in attesa di (`L`).
3.  Prima che (`L`) possa rilasciare (`S`), il processo a priorità media (`M`) diventa pronto per l'esecuzione. Poiché la priorità di (`M`) è superiore a quella di (`L`), (`M`) esercita la prelazione su (`L`).
4.  *Risultato anomalo*: (`M`) viene eseguito al posto di (`L`), ritardando indirettamente il completamento di (`L`) e bloccando l'esecuzione del processo (`H`) a priorità massima.

#### Protocollo di Ereditarietà delle Priorità (Priority Inheritance Protocol)
Per risolvere il problema, i sistemi operativi adottano il **protocollo di ereditarietà delle priorità**: qualsiasi processo che detiene una risorsa contesa da un processo a priorità superiore eredita temporaneamente la priorità del richiedente più prioritario.
*   Nel nostro scenario: (`L`) eredita la priorità di (`H`), impedendo a (`M`) di esercitare la prelazione su (`L`).
*   Appena (`L`) rilascia la risorsa (`S`), perde la priorità ereditata tornando al suo livello originale, e (`H`) ottiene immediatamente la risorsa e la CPU.

#### Il Caso Storico: Mars Pathfinder (1997)
Sulla sonda spaziale Mars Pathfinder, il robot *Sojourner rover* eseguiva il sistema operativo real-time VxWorks. Il thread ad alta priorità per la gestione del bus `bc_dist` condivideva una risorsa protetta da mutex con il thread a bassa priorità meteorologico `asi/met`. Un insieme di thread a media priorità prelazionava `asi/met`, impedendogli di rilasciare il lock. Di conseguenza, `bc_dist` andava in attesa prolungata, provocando l'intervento del watchdog timer (`bc_sched`) che resettava continuamente l'intero calcolatore di bordo. Il problema venne risolto dalla Terra abilitando via software l'ereditarietà delle priorità sui semafori di VxWorks.

---

## 6.9 Valutazione delle Soluzioni (Evaluation of Alternative Approaches)

### Confronto tra Approcci Ottimistici e Pessimistici
La scelta dello strumento di sincronizzazione appropriato dipende fortemente dall'architettura hardware e dal livello di **contesa** (contention) tra i thread:

*   **Approccio ottimistico (Lock-Free / basato su CAS)**: il thread tenta l'aggiornamento confidando nell'assenza di interferenze; se rileva una collisione, ripete l'operazione ciclicamente fino al successo.
*   **Approccio pessimistico (Lock tradizionali: Mutex / Semafori)**: il thread assume che vi saranno conflitti e acquisisce preventivamente il lock, sospendendosi in caso di contesa.

### Tabella Comparativa delle Prestazioni in Base alla Contesa

| Livello di Contesa | Strumento Preferibile | Motivazione Tecnica e Comportamento del Sistema |
| :--- | :--- | :--- |
| **Nessuna contesa** (No contention) | **CAS / Lock-Free** (o Spinlock) | Entrambi sono rapidi, ma CAS evita l'overhead di allocazione/acquisizione della struttura di lock. |
| **Contesa moderata** (Moderate contention) | **CAS / Lock-Free** | CAS ha esito positivo nella maggior parte dei casi; gli eventuali fallimenti richiedono solo pochi cicli di retry, risultando nettamente più veloce rispetto al costoso cambio di contesto dei mutex. |
| **Alta contesa** (High contention) | **Sincronizzazione tradizionale** (Mutex / Semafori con blocco) | Sotto carichi estremi, i cicli continui di retry di CAS saturano i bus e sprecano cicli di clock; i lock tradizionali sospendono i thread liberando la CPU per attività utili. |

---

## 6.10 Sommario (Summary)

Il capitolo stabilisce i fondamenti della sincronizzazione nei sistemi operativi:
*   Una **corsa critica** compromette la coerenza dei dati condivisi a causa dell'esecuzione concorrente non controllata.
*   Il **problema della sezione critica** richiede tre proprietà imprescindibili: mutua esclusione, progresso e attesa limitata.
*   Le soluzioni puramente software (es. **algoritmo di Peterson**) falliscono sulle architetture moderne a causa del riordino delle istruzioni.
*   Il supporto hardware interviene con **barriere di memoria**, **istruzioni atomiche** (`test_and_set`, `compare_and_swap`) e **variabili atomiche**.
*   Gli strumenti del sistema operativo spaziano dai **lock mutex** a basso livello (utilizzabili come spinlock) ai **semafori** (binari o contatori, con code d'attesa e primitive `sleep`/`wakeup`).
*   I **monitor** incapsulano dati e procedure offrendo mutua esclusione automatica a livello di linguaggio, sfruttando variabili `condition` con primitive `wait()` e `signal()`.
*   I problemi di **liveness** (stallo, starvation e inversione di priorità) richiedono un'attenta progettazione, tramite algoritmi specifici e protocolli come l'ereditarietà delle priorità.

---

## A) Concetti Chiave

1.  **Processo cooperante**: Processo che può influenzare o essere influenzato da altri processi in esecuzione nel sistema mediante condivisione di memoria o messaggi.
2.  **Corsa critica (Race Condition)**: Condizione in cui più processi manipolano concorrentemente dati condivisi e l'esito dipende dalla sequenza temporale di esecuzione.
3.  **Sezione critica (Critical Section)**: Segmento di codice in cui un processo accede a risorse o variabili condivise modificabili.
4.  **Mutua esclusione (Mutual Exclusion)**: Proprietà che garantisce che un solo processo alla volta possa operare nella propria sezione critica.
5.  **Progresso (Progress)**: Garanzia che la scelta del processo che deve entrare nella sezione critica non possa essere bloccata da processi esterni né rimandata all'infinito.
6.  **Attesa limitata (Bounded Waiting)**: Garanzia che il numero di ingressi nella sezione critica consentiti ad altri processi dopo una richiesta sia strettamente limitato, evitando la starvation.
7.  **Barriera di memoria (Memory Barrier)**: Istruzione hardware che forza il completamento e la visibilità delle modifiche in memoria prima di eseguire le istruzioni successive.
8.  **Compare-and-Swap (CAS)**: Istruzione macchina atomica a tre operandi che assegna un nuovo valore a una parola di memoria solo se il valore attuale corrisponde a quello atteso.
9.  **Lock Mutex**: Strumento software di sincronizzazione basato su flag di disponibilità e operazioni atomiche `acquire()` e `release()`.
10. **Spinlock**: Tipo di lock che utilizza l'attesa attiva (ciclamento continuo sulla CPU), vantaggioso solo per sezioni critiche brevi e sistemi multicore.
11. **Semaforo (Semaphore)**: Variabile intera gestita atomicamente con primitive `wait()` e `signal()`, usata per mutua esclusione, allocazione risorse e sincronizzazione di sequenza.
12. **Monitor**: Costrutto linguistico ad alto livello basato su un tipo di dato astratto con mutua esclusione automatica per tutte le sue procedure interne.
13. **Variabile condition**: Struttura di sincronizzazione all'interno dei monitor dotata di code d'attesa e gestita dalle operazioni `wait()` e `signal()`.
14. **Stallo (Deadlock)**: Situazione di blocco permanente in cui due o più processi attendono reciprocamente eventi che solo essi stessi possono generare.
15. **Inversione di priorità (Priority Inversion)**: Anomalia di scheduling in cui un task a priorità elevata è costretto ad attendere il rilascio di una risorsa da parte di un task a priorità inferiore, a sua volta prelazionato da task a priorità intermedia.

---

## B) Collegamenti con Altri Argomenti del Corso

*   **Capitolo 3 (Processi)**: Il problema della sincronizzazione nasce direttamente dal modello di comunicazione a memoria condivisa (*bounded-buffer* del produttore/consumatore) e dalla presenza di strutture dati condivise del kernel suscettibili di corse critiche durante la `fork()` o l'aggiornamento dei PCB.
*   **Capitolo 4 (Thread e Concorrenza)**: La moltiplicazione dei flussi di controllo all'interno del medesimo spazio di indirizzamento amplifica le problematiche di consistenza sui dati condivisi nelle architetture multicore.
*   **Capitolo 5 (Scheduling della CPU)**: Lo scheduling con diritto di prelazione è la causa diretta che scatena le corse critiche sui dati condivisi quando un processo viene interrotto nel bel mezzo di un aggiornamento. Inoltre, la scelta tra spinlock e mutex con blocco dipende strettamente dal costo temporale del context switch gestito dal dispatcher.
*   **Capitolo 7 (Esempi di Sincronizzazione)**: Gli strumenti teorici del Capitolo 6 trovano applicazione concreta nei problemi classici (lettori-scrittori, filosofi a cena) e nelle API standard reali (POSIX Pthreads, primitive kernel di Linux e Windows, librerie di concorrenza in Java).
*   **Capitolo 8 (Stallo dei Processi)**: L'uso scorretto o non coordinato di lock mutex e semafori rappresenta la principale causa di deadlock nei sistemi operativi contemporanei, formalizzato come problema di liveness.
*   **Capitolo 17 (Protezione)**: Poiché i monitor non possono impedire accessi diretti o non cooperativi da parte di processi malevoli, la sicurezza dell'accesso alle risorse condivise richiede meccanismi e domini di protezione applicati a livello di sistema.

---

## C) Possibili Domande d'Esame

### Domande Teoriche
1.  **Definire formalmente i tre requisiti per una soluzione valida al problema della sezione critica**, evidenziando la differenza concettuale tra *progresso* e *attesa limitata*.
2.  **Spiegare il funzionamento dell'algoritmo di Peterson per due processi**, discutere la dimostrazione della mutua esclusione e chiarire perché tale algoritmo non garantisce la correttezza sulle moderne architetture multicore.
3.  **Descrivere il funzionamento delle istruzioni atomiche hardware `test_and_set()` e `compare_and_swap()`**, illustrando come CAS possa essere impiegata per garantire l'attesa limitata per \\(n\\) processi.
4.  **Analizzare le differenze tra semafori con attesa attiva (spinlock) e semafori con blocco/sospensione**, specificando le strutture dati coinvolte, il significato del valore negativo del semaforo e i criteri architetturali per la scelta tra i due.
5.  **Descrivere il costrutto del Monitor**, il funzionamento delle variabili `condition`, le differenze tra le discipline di segnalazione *signal-and-wait* e *signal-and-continue*, e come il monitor si differenzi concettualmente dai semafori.

### Esercizi Tipo
1.  **Esercizio (Implementazione di Mutex con CAS)**:
    Data la seguente struttura dati per un lock:
    ```c
    typedef struct {
        int available;
    } lock;
    ```
    dove `available == 0` indica che il lock è libero e `available == 1` che è occupato, scrivere lo pseudocodice delle funzioni `acquire(lock *mutex)` e `release(lock *mutex)` utilizzando esclusivamente l'istruzione atomica `compare_and_swap()`, includendo l'opportuna inizializzazione.
2.  **Esercizio (Sincronizzazione con Semafori)**:
    Si considerino tre processi concorrenti \\(P_1\\), \\(P_2\\) e \\(P_3\\), ciascuno contenente una specifica istruzione fondamentale: \\(S_1\\) in \\(P_1\\), \\(S_2\\) in \\(P_2\\) e \\(S_3\\) in \\(P_3\\). Si progetti uno schema di sincronizzazione basato su semafori che imponga il seguente ordine parziale di esecuzione: \\(S_1\\) deve terminare prima che \\(S_2\\) possa iniziare, e sia \\(S_1\\) che \\(S_2\\) devono terminare prima che \\(S_3\\) possa iniziare. Indicare i semafori utilizzati, la loro inizializzazione e le istruzioni `wait()` e `signal()` da inserire nei tre processi.
3.  **Esercizio (Inversione di Priorità e Liveness)**:
    Si consideri un sistema con tre processi \\(P_{\text{low}}\\), \\(P_{\text{med}}\\) e \\(P_{\text{high}}\\) (con priorità \\(P_{\text{low}} < P_{\text{med}} < P_{\text{high}}\\)) che condividono una risorsa \\(R\\) protetta da un semaforo binario. Tracciare un diagramma temporale che mostri l'insorgere del fenomeno dell'inversione di priorità in presenza di uno scheduler con prelazione, spiegando come il *protocollo di ereditarietà delle priorità* impedisca tale anomalia.

