# Capitolo 8: Stallo dei Processi (Deadlocks)

## 8.1 Modello di Sistema (System Model)
Un sistema di calcolo è costituito da un numero finito di risorse distribuite tra diversi thread (o processi) concorrenti in competizione per il loro possesso. Le risorse si suddividono in **tipi di risorse** (o classi) \\(R_1, R_2, \dots, R_m\\), ciascuna composta da un numero \\(W_i \ge 1\\) di istanze identiche ed equivalenti. 
* Esempi di tipi di risorsa fisici comprendono cicli di CPU, memoria centrale, interfacce di rete e lettori DVD.
* Esempi di tipi di risorsa logici comprendono file, semafori, variabili di condizione e **lock di mutua esclusione** (mutex lock).

Se un thread richiede un'istanza di una determinata classe di risorsa, l'assegnazione di una qualsiasi delle sue istanze deve soddisfare indistintamente la richiesta; in caso contrario, le istanze non sono identiche e la classificazione delle risorse è errata. Nei sistemi moderni, a ciascun lock viene assegnata una propria classe di risorsa specifica, poiché ogni lock protegge una determinata struttura dati (es. una coda o una lista concatenata).

### Sequenza Standard di Utilizzo delle Risorse
Nelle ordinarie condizioni operative, l'accesso a una risorsa da parte di un thread deve rispettare rigorosamente la seguente sequenza:
1. **Richiesta** (**Request**): il thread richiede l'istanza della risorsa attraverso opportune interfacce di sistema. Se la risorsa non è immediatamente disponibile (ad esempio un lock già trattenuto da un altro thread), il richiedente deve attendere.
2. **Uso** (**Use**): il thread opera sulla risorsa (es. esegue la propria sezione critica protetta da mutex o legge/scrive un file).
3. **Rilascio** (**Release**): il thread restituisce la risorsa al sistema affinché possa essere riassegnata.

La richiesta e il rilascio delle risorse gestite dal kernel avvengono mediante chiamate di sistema (system call):
* Per le periferiche: `request()` e `release()`;
* Per i file: `open()` e `close()`;
* Per la memoria: `allocate()` e `free()`;
* Per i semafori e i mutex: le primitive `wait()`/`signal()` e `acquire()`/`release()`.

Il sistema operativo mantiene una tabella centrale delle risorse in cui registra lo stato di disponibilità di ogni risorsa e il thread a cui è correntemente allocata; se una risorsa è occupata, il thread richiedente viene sospeso e inserito nella relativa coda d'attesa.

### Definizione Formale di Stallo (Deadlock)
Un insieme di thread si trova in una situazione di **stallo** (**deadlock**) quando ogni thread appartenente all'insieme attende un evento che può essere provocato esclusivamente da un altro thread appartenente all'insieme stesso. Gli eventi tipici sono l'acquisizione e il rilascio di risorse fisiche o logiche, ma possono derivare anche da operazioni di IPC o dalla ricezione di messaggi su socket di rete.

---

## 8.2 Situazioni di Stallo in Applicazioni Multithread (Deadlocks in Multithreaded Applications)
Negli ambienti multithread contemporanei, l'utilizzo non ordinato delle primitive di sincronizzazione (es. Pthreads mutex) è la causa principale di stallo a livello applicativo.

Si considerino due lock mutex inizializzati tramite la funzione `pthread_mutex_init()` e gestiti tramite `pthread_mutex_lock()` e `pthread_mutex_unlock()`:

```c
/* Creazione e inizializzazione dei mutex */
pthread_mutex_t first_mutex;
pthread_mutex_t second_mutex;

pthread_mutex_init(&first_mutex, NULL);
pthread_mutex_init(&second_mutex, NULL);

/* Codice eseguito da thread_one */
void *do_work_one(void *param) {
    pthread_mutex_lock(&first_mutex);
    pthread_mutex_lock(&second_mutex);
    /* Sezione Critica */
    pthread_mutex_unlock(&second_mutex);
    pthread_mutex_unlock(&first_mutex);
    pthread_exit(0);
}

/* Codice eseguito da thread_two */
void *do_work_two(void *param) {
    pthread_mutex_lock(&second_mutex);
    pthread_mutex_lock(&first_mutex);
    /* Sezione Critica */
    pthread_mutex_unlock(&first_mutex);
    pthread_mutex_unlock(&second_mutex);
    pthread_exit(0);
}
```

* **Dinamica dello stallo**: se `thread_one` acquisisce `first_mutex` e, prima che possa acquisire `second_mutex`, si verifica un context switch che consente a `thread_two` di acquisire `second_mutex`, entrambi i thread rimarranno bloccati indefinitamente. `thread_one` attende che `thread_two` rilasci `second_mutex`, mentre `thread_two` attende che `thread_one` rilasci `first_mutex`.
* **Ruolo dello scheduler**: lo stallo non si manifesta in modo deterministico a ogni esecuzione. Se `thread_one` ottiene e rilascia entrambi i lock prima che `thread_two` tenti di acquisire `second_mutex`, il programma termina correttamente. Questa dipendenza dall'interleaving temporale gestito dallo scheduler della CPU rende i deadlock estremamente complessi da riprodurre, identificare e sottoporre a test.

### 8.2.1 Situazioni di Stallo Attivo (Livelock)
Lo **stallo attivo** (**livelock**) rappresenta un altro fallimento delle proprietà di **vitalità** (**liveness**). 
* **Differenza rispetto al deadlock**: nel deadlock i thread sono bloccati nello stato d'attesa (waiting/sleeping) senza consumare CPU. Nel livelock i thread modificano continuamente il proprio stato ed eseguono istruzioni sulla CPU, ma tentano ripetutamente un'azione che fallisce in modo simmetrico, senza compiere alcun progresso computazionale utile.
* **Esempio tipico**: si verifica quando i thread utilizzano primitive non bloccanti come `pthread_mutex_trylock()`: se un thread non riesce ad acquisire il secondo lock, rilascia il primo per evitare il deadlock e ritenta immediatamente. Se due thread eseguono questo rilascio e tentativo all'unisono, continueranno ad acquisire, rilasciare e riprovare all'infinito.
* **Soluzione al livelock**: introdurre un ritardo casuale prima di ripetere il tentativo (strategia mutuata dalle collisioni nelle reti Ethernet con algoritmo di backoff casuale).

---

## 8.3 Caratterizzazione delle Situazioni di Stallo (Deadlock Characterization)

### 8.3.1 Condizioni Necessarie (Necessary Conditions)
Uno stallo può verificarsi all'interno di un sistema se e solo se sussistono **simultaneamente** le seguenti quattro condizioni (condizioni di Coffman):
1. **Mutua esclusione** (**Mutual exclusion**): almeno una risorsa deve essere non condivisibile; un solo thread alla volta può utilizzarla.
2. **Possesso e attesa** (**Hold and wait**): un thread deve detenere attualmente almeno una risorsa e contemporaneamente trovarsi in attesa di acquisire ulteriori risorse assegnate ad altri thread.
3. **Assenza di prelazione** (**No preemption**): le risorse non possono essere sottratte forzatamente; possono essere rilasciate solo in modo volontario dal thread che le possiede, dopo il completamento del proprio task.
4. **Attesa circolare** (**Circular wait**): deve esistere un insieme ordinato di thread in attesa \\(\{T_0, T_1, \dots, T_n\}\\) tale che \\(T_0\\) attende una risorsa posseduta da \\(T_1\\), \\(T_1\\) attende una risorsa posseduta da \\(T_2\\), ..., \\(T_{n-1}\\) attende una risorsa posseduta da \\(T_n\\), e \\(T_n\\) attende una risorsa posseduta da \\(T_0\\).

*[NOTA: L'attesa circolare implica la condizione di possesso e attesa, rendendo le quattro condizioni non del tutto indipendenti tra loro; tuttavia, l'analisi separata di ciascuna è indispensabile per progettare strategie di prevenzione mirate.]*

### 8.3.2 Grafo di Assegnazione delle Risorse (Resource-Allocation Graph, RAG)
Le situazioni di stallo possono essere formalizzate tramite un grafo orientato \\(G = (V, E)\\):
* L'insieme dei vertici \\(V\\) è partizionato in due insiemi disgiunti:
  * \\(T = \{T_1, T_2, \dots, T_n\}\\): insieme dei nodi thread/processi (rappresentati graficamente come cerchi).
  * \\(R = \{R_1, R_2, \dots, R_m\}\\): insieme dei nodi classe di risorsa (rappresentati graficamente come rettangoli contenenti tanti punti quanti sono le istanze disponibili).
* L'insieme degli archi orientati \\(E\\) si distingue in:
  * **Arco di richiesta** (**request edge**): \\(T_i \to R_j\\), diretto dal thread al tipo di risorsa, indicante che \\(T_i\\) ha richiesto un'istanza di \\(R_j\\) ed è attualmente in attesa.
  * **Arco di assegnazione** (**assignment edge**): \\(R_j \to T_i\\), diretto da un punto istanza interno a \\(R_j\\) verso il thread \\(T_i\\), indicante che l'istanza è stata allocata a \\(T_i\\).

#### Teoremi Fondamentali del Grafo di Assegnazione
* **Assenza di cicli**: se il grafo non contiene cicli, il sistema **non si trova** in una situazione di stallo.
* **Presenza di cicli**:
  * Se ogni classe di risorsa contiene **una sola istanza**, la presenza di un ciclo è condizione **necessaria e sufficiente** per l'esistenza di uno stallo.
  * Se almeno una classe di risorsa contiene **più istanze**, la presenza di un ciclo è condizione **necessaria ma non sufficiente**. Può esistere un ciclo senza stallo qualora un processo esterno al ciclo detenga una risorsa coinvolta e, terminando, la rilasci, spezzando la catena d'attesa (come illustrato nella Figura 8.6 del testo).

---

## 8.4 Metodi per la Gestione delle Situazioni di Stallo (Methods for Handling Deadlocks)
Esistono tre strategie fondamentali per affrontare il problema del deadlock nei sistemi operativi:
1. **Ignorare il problema** (**Ostrich Algorithm**): fingere che gli stalli non si verifichino mai nel sistema.
2. **Prevenzione o Evitamento**: utilizzare protocolli rigidi per impedire a priori che il sistema possa mai entrare in uno stato di stallo:
   * **Prevenzione dello stallo** (**Deadlock Prevention**): invalida strutturalmente almeno una delle 4 condizioni necessarie.
   * **Evitamento dello stallo** (**Deadlock Avoidance**): richiede informazioni dinamiche a priori sulle risorse massime per mantenere il sistema costantemente in uno "stato sicuro".
3. **Rilevamento e Ripristino** (**Deadlock Detection and Recovery**): permettere al sistema di incorrere in stalli, monitorarne periodicamente lo stato mediante algoritmi di rilevamento ed eseguire azioni correttive di ripristino.

### La Scelta Pragmatica dei Sistemi Operativi Reali
I sistemi operativi ad uso generale (inclusi Linux, Windows e macOS) adottano la prima soluzione. Le motivazioni sono prevalentemente di ordine prestazionale ed economico: gli stalli si verificano con frequenza relativamente bassa e il costo continuo in termini di overhead computazionale imposto da algoritmi preventivi o di rilevamento degraderebbe costantemente le prestazioni globali del calcolatore. La gestione delle condizioni di stallo viene pertanto delegata ai programmatori applicativi e del kernel.

---

## 8.5 Prevenzione delle Situazioni di Stallo (Deadlock Prevention)
La prevenzione consiste nell'introdurre vincoli sui protocolli di richiesta delle risorse tali da garantire che almeno una delle quattro condizioni necessarie non possa verificarsi.

### 8.5.1 Mutua Esclusione (Mutual Exclusion)
* **Meccanismo**: rendere tutte le risorse condivisibili simultaneamente.
* **Applicabilità e limiti**: le risorse di sola lettura (come i file in sola lettura) sono intrinsecamente condivisibili e non provocano stalli. Tuttavia, le risorse essenziali per la sincronizzazione (lock mutex, semafori, stampanti, regioni di memoria esclusive) non possono per loro natura essere condivise, rendendo impossibile prevenire gli stalli negando la mutua esclusione.

### 8.5.2 Possesso e Attesa (Hold and Wait)
Per impedire che un thread trattenga risorse mentre ne richiede altre, si adottano due protocolli alternativi:
1. **Allocazione globale preventiva**: ogni thread deve dichiarare, richiedere e vedersi assegnate tutte le risorse necessarie prima di iniziare l'esecuzione.
2. **Richiesta a rilascio totale**: un thread può richiedere risorse solo quando non ne possiede alcuna; se necessita di ulteriori risorse, deve prima rilasciare tutte quelle correntemente detenute.
* **Svantaggi**:
  * **Basso utilizzo delle risorse**: le risorse rimangono bloccate e inutilizzate per lunghi intervalli di tempo in cui il thread non ne fa effettivo uso.
  * **Attesa indefinita** (**Starvation**): un processo che necessita contemporaneamente di molte risorse popolari potrebbe attendere indefinitamente poiché almeno una di esse risulta sempre allocata ad altri.

### 8.5.3 Assenza di Prelazione (No Preemption)
Per negare l'assenza di prelazione si applicano protocolli di rilascio forzato:
* **Protocollo**: se un thread in possesso di risorse richiede un'altra risorsa che non può essergli immediatamente accordata, tutte le sue risorse subiscono la prelazione implicita e vengono rilasciate. Il thread viene sospeso e potrà ripartire solo quando otterrà sia le risorse sottratte sia quella nuova richiesta.
* **Variante**: se una risorsa richiesta è occupata da un altro thread a sua volta in attesa di ulteriori risorse, la risorsa viene sottratta a quest'ultimo e assegnata al richiedente.
* **Applicabilità**: questo schema è utilizzabile solo per risorse il cui stato può essere salvato e ripristinato agilmente in memoria (es. registri della CPU, pagine di memoria o contesti transazionali di database). Non è applicabile a lock mutex o semafori.

### 8.5.4 Attesa Circolare (Circular Wait)
È l'unica tecnica di prevenzione realmente pratica ed efficace per le risorse di sincronizzazione.
* **Meccanismo formale**: si impone un ordinamento totale su tutti i tipi di risorsa \\(R = \{R_1, R_2, \dots, R_m\}\\) attraverso una funzione iniettiva \\(F: R \to \mathbb{N}\\) che assegna un numero naturale univoco a ciascuna classe di risorsa.
* **Protocollo d'accesso**:
  * Un thread può richiedere inizialmente una qualsiasi risorsa \\(R_i\\). Successivamente, può richiedere un'ulteriore risorsa \\(R_j\\) **se e solo se** \\(F(R_j) > F(R_i)\\).
  * In alternativa, prima di richiedere \\(R_j\\), il thread deve rilasciare tutte le risorse \\(R_k\\) tali che \\(F(R_k) \ge F(R_j)\\).
  * Richieste multiple dello stesso tipo devono essere avanzate in un'unica chiamata atomica.

#### Dimostrazione per Assurdo
Supponiamo che esista un'attesa circolare tra i thread $\{T_0, T_1, \dots, T_n\}$, dove ciascun $T_i$ possiede la risorsa $R_i$ e attende la risorsa $R_{i+1}$ posseduta da $T_{i+1}$ (con aritmetica modulare tale che $T_n$ attende $R_0$ posseduta da $T_0$). In base al protocollo di richiesta crescente, deve valere:
$$F(R_0) < F(R_1) < F(R_2) < \dots < F(R_n) < F(R_0)$$
Per la proprietà transitiva della relazione d'ordine sui numeri naturali, ne deriverebbe che $F(R_0) < F(R_0)$, il che costituisce una contraddizione logica insanabile. Pertanto, l'attesa circolare non può sussistere.

#### Casi Limite: Lock Dinamici e Strumenti di Supporto
* **Lock dinamici**: se i lock vengono passati dinamicamente come parametri a una funzione (es. transazione bancaria tra conti correnti), l'ordine dei parametri può violare l'ordinamento globale:

```c
void transaction(Account from, Account to, double amount) {
    mutex lock1 = get_lock(from);
    mutex lock2 = get_lock(to);
    acquire(lock1);
    acquire(lock2);
    withdraw(from, amount);
    deposit(to, amount);
    release(lock2);
    release(lock1);
}
```

Se due thread invocano concorrentemente `transaction(ContoA, ContoB, 25.0)` e `transaction(ContoB, ContoA, 50.0)`, l'ordine di invocazione determina un'inversione nell'acquisizione dei lock, causando stallo. In linguaggi come Java, il problema si risolve ordinando l'acquisizione in base a `System.identityHashCode(Object)`.
* **Strumenti di convalida**: il kernel Linux include **lockdep**, un analizzatore di dipendenze che traccia dinamicamente l'acquisizione e il rilascio dei lock in esecuzione per segnalare potenziali violazioni d'ordine e stalli causati da spinlock usati in gestori d'interruzione con interrupt abilitati.

---

## 8.6 Evitare le Situazioni di Stallo (Deadlock Avoidance)
A differenza della prevenzione, l'evitamento non impone restrizioni a priori sui pattern di richiesta. Il sistema operativo richiede che ciascun processo dichiari a priori il proprio **fabbisogno massimo** di risorse di ciascun tipo e, a ogni richiesta, valuta dinamicamente lo stato di assegnazione, concedendo la risorsa solo se la transizione mantiene il sistema in uno stato sicuro.

### 8.6.1 Stato Sicuro (Safe State)
Uno stato del sistema è definito **sicuro** (**safe state**) se esiste una **sequenza sicura** (**safe sequence**) di processi $\langle T_0, T_1, \dots, T_{n-1} \rangle$ tale che, per ciascun $T_i$, le risorse che esso può ancora richiedere possono essere soddisfatte impiegando:
$$\text{Risorse Attualmente Disponibili} + \sum_{j < i} \text{Risorse Assegnate a } T_j$$

Se le risorse per $T_i$ non sono immediatamente disponibili, $T_i$ può attendere che tutti i processi precedenti $T_j$ (\\(j < i\\)) completino l'esecuzione e rilascino le proprie risorse.

#### Relazione tra Stati Sicuri, Non Sicuri e Stallo
* Se il sistema è in uno **stato sicuro**, non possono verificarsi situazioni di stallo.
* Se il sistema è in uno **stato non sicuro** (**unsafe state**), **esiste la possibilità** che si verifichi uno stallo (lo stallo è un sottoinsieme proprio dello stato non sicuro).
* L'obiettivo dell'evitamento è impedire che il sistema effettui una transizione da stato sicuro a stato non sicuro.

```
+---------------------------------------+
| Spazio degli Stati Non Sicuri         |
|   +-------------------------------+   |
|   | Spazio degli Stati di Stallo  |   |
|   | (Deadlock)                    |   |
|   +-------------------------------+   |
+---------------------------------------+
=========================================
| Spazio degli Stati Sicuri (Safe)      |
+---------------------------------------+
```

#### Esempio a Singolo Tipo di Risorsa
Si consideri un sistema con 12 risorse identiche e 3 processi:
* \\(T_0\\): Richiesta Massima = 10, Istanze Assegnate = 5, Necessità Residua = 5.
* \\(T_1\\): Richiesta Massima = 4, Istanze Assegnate = 2, Necessità Residua = 2.
* \\(T_2\\): Richiesta Massima = 9, Istanze Assegnate = 2, Necessità Residua = 7.
* Risorse assegnate = \\(5 + 2 + 2 = 9\\). Risorse disponibili = \\(12 - 9 = 3\\).

Lo stato iniziale è sicuro con sequenza sicura $\langle T_1, T_0, T_2 \rangle$:
1. $T_1$ richiede al più 2 istanze; le 3 disponibili bastano. $T_1$ termina e rilascia 2 istanze (disponibili = 5).
2. $T_0$ richiede 5 istanze; le 5 disponibili bastano. $T_0$ termina e rilascia 5 istanze (disponibili = 10).
3. $T_2$ richiede 7 istanze; le 10 disponibili bastano. $T_2$ termina e rilascia tutte le risorse.

Se all'istante $t_1$ il processo $T_2$ richiede e ottiene 1 risorsa aggiuntiva, il sistema passa a uno stato non sicuro: le risorse disponibili scendono a 2. Solo $T_1$ può completare, portando le disponibili a 4. Poiché $T_0$ necessita di 5 e $T_2$ di 6, se entrambi avanzano la richiesta massima, il sistema entra in stallo irreversibile. L'algoritmo di evitamento avrebbe dovuto sospendere $T_2$.

### 8.6.2 Algoritmo con Grafo di Assegnazione delle Risorse (Singola Istanza)
Applicabile quando ogni tipo di risorsa dispone di una singola istanza.
* **Arco di rivendicazione** (**claim edge**): \\(T_i \to R_j\\), rappresentato con linea tratteggiata, indica che il thread \\(T_i\\) potrà richiedere la risorsa \\(R_j\\) in un momento futuro. Tutti gli archi di rivendicazione devono essere dichiarati a priori.
* **Dinamica degli archi**:
  * Quando \\(T_i\\) richiede \\(R_j\\), l'arco tratteggiato di rivendicazione \\(T_i \to R_j\\) diventa un arco continuo di richiesta \\(T_i \to R_j\\).
  * Se la richiesta è accolta, l'arco \\(T_i \to R_j\\) si converte in arco di assegnazione \\(R_j \to T_i\\).
  * Quando la risorsa viene rilasciata da \\(T_i\\), \\(R_j \to T_i\\) si riconverte in arco di rivendicazione tratteggiato \\(T_i \to R_j\\).
* **Criterio di assegnazione**: la richiesta \\(T_i \to R_j\\) viene soddisfatta solo se la trasformazione dell'arco in \\(R_j \to T_i\\) **non genera alcun ciclo** nel grafo. La presenza di un ciclo indica il passaggio a uno stato non sicuro.
* **Complessità temporale**: la verifica dell'assenza di cicli richiede un costo computazionale pari a \\(O(n^2)\\), dove \\(n\\) è il numero di thread.

### 8.6.3 Algoritmo del Banchiere (Banker's Algorithm)
Ideato da Dijkstra per sistemi con risorse ad istanze multiple. Il nome deriva dall'analogia con una banca che non assegna mai il denaro disponibile in modo tale da non poter più soddisfare le linee di credito massime dei clienti.

#### Strutture Dati (per $n$ thread e $m$ tipi di risorse)
* `Available` (`Disponibili`): vettore di dimensione \\(m\\). Se \\(\text{Available}[j] = k\\), vi sono \\(k\\) istanze disponibili del tipo di risorsa \\(R_j\\).
* `Max` (`Massimo`): matrice \\(n \times m\\). Se \\(\text{Max}[i, j] = k\\), il thread \\(T_i\\) può richiedere al massimo \\(k\\) istanze di \\(R_j\\).
* `Allocation` (`Assegnate`): matrice \\(n \times m\\). Se \\(\text{Allocation}[i, j] = k\\), al thread \\(T_i\\) sono correntemente assegnate \\(k\\) istanze di \\(R_j\\).
* `Need` (`Necessità`): matrice \\(n \times m\\). Se \\(\text{Need}[i, j] = k\\), \\(T_i\\) necessita di ulteriori \\(k\\) istanze di \\(R_j\\) per completare il proprio compito:
$$\text{Need}[i, j] = \text{Max}[i, j] - \text{Allocation}[i, j]$$

*Notazione vettoriale*: $X \le Y \iff X[k] \le Y[k], \; \forall k \in \{1, \dots, m\}$.

#### 8.6.3.1 Algoritmo di Verifica della Sicurezza (Safety Algorithm)
Determina se lo stato attuale del sistema è sicuro:
1. Siano `Work` un vettore di lunghezza $m$ e `Finish` un vettore booleano di lunghezza $n$. Inizializza:
   $$\text{Work} = \text{Available}$$
   $$\text{Finish}[i] = \text{false}, \quad \forall i \in \{0, 1, \dots, n-1\}$$
2. Cerca un indice $i$ tale che valgano simultaneamente:
   * a) \\(\text{Finish}[i] == \text{false}\\)
   * b) \\(\text{Need}_i \le \text{Work}\\)
   Se non esiste alcun indice $i$, procedi al passo 4.
3. Simula il completamento del processo $T_i$:
   $$\text{Work} = \text{Work} + \text{Allocation}_i$$
   $$\text{Finish}[i] = \text{true}$$
   Torna al passo 2.
4. Se $\text{Finish}[i] == \text{true}$ per ogni $i$, allora il sistema si trova in uno **stato sicuro**.
* **Complessità computazionale**: l'algoritmo richiede un ordine di operazioni pari a \\(O(m \times n^2)\\).

#### 8.6.3.2 Algoritmo di Richiesta delle Risorse (Resource-Request Algorithm)
Valuta l'accoglibilità di un vettore di richiesta $\text{Request}_i$ avanzato dal thread $T_i$:
1. Se $\text{Request}_i \le \text{Need}_i$, procedi al passo 2. Altrimenti, solleva una condizione di errore (il thread ha superato la sua dichiarazione massima).
2. Se $\text{Request}_i \le \text{Available}$, procedi al passo 3. Altrimenti, il thread $T_i$ deve attendere poiché le risorse richieste non sono sufficienti.
3. Simula provvisoriamente l'allocazione modificando le strutture dati di sistema:
   $$\text{Available} = \text{Available} - \text{Request}_i$$
   $$\text{Allocation}_i = \text{Allocation}_i + \text{Request}_i$$
   $$\text{Need}_i = \text{Need}_i - \text{Request}_i$$
4. Esegui il *Safety Algorithm* sullo stato modificato:
   * Se il nuovo stato è sicuro, le risorse vengono **effettivamente assegnate** a \\(T_i\\).
   * Se il nuovo stato è non sicuro, \\(T_i\\) viene messo in attesa e lo stato precedente di assegnazione viene integralmente ripristinato.

#### 8.6.3.3 Esempio Completo del Banchiere
Si consideri un sistema con 5 processi (\\(P_0, P_1, P_2, P_3, P_4\\)) e 3 tipi di risorse: $A$ (10 istanze), $B$ (5 istanze), $C$ (7 istanze).

**Snapshot allo stato iniziale $T_0$**:

| Processo | Allocation (\\(A, B, C\\)) | Max (\\(A, B, C\\)) | Available (\\(A, B, C\\)) | Need (\\(A, B, C\\)) |
| :---: | :---: | :---: | :---: | :---: |
| \\(P_0\\) | 0 1 0 | 7 5 3 | **3 3 2** | 7 4 3 |
| \\(P_1\\) | 2 0 0 | 3 2 2 | | 1 2 2 |
| \\(P_2\\) | 3 0 2 | 9 0 2 | | 6 0 0 |
| \\(P_3\\) | 2 1 1 | 2 2 2 | | 0 1 1 |
| \\(P_4\\) | 0 0 2 | 4 3 3 | | 4 3 1 |

* Esecuzione del Safety Algorithm:
  1. $\text{Need}_1 = (1, 2, 2) \le \text{Work}(3, 3, 2) \implies \text{Work} = (3, 3, 2) + (2, 0, 0) = (5, 3, 2)$, $\text{Finish} = \text{true}$.
  2. $\text{Need}_3 = (0, 1, 1) \le \text{Work}(5, 3, 2) \implies \text{Work} = (5, 3, 2) + (2, 1, 1) = (7, 4, 3)$, $\text{Finish} = \text{true}$.
  3. $\text{Need}_4 = (4, 3, 1) \le \text{Work}(7, 4, 3) \implies \text{Work} = (7, 4, 3) + (0, 0, 2) = (7, 4, 5)$, $\text{Finish} = \text{true}$.
  4. $\text{Need}_2 = (6, 0, 0) \le \text{Work}(7, 4, 5) \implies \text{Work} = (7, 4, 5) + (3, 0, 2) = (10, 4, 7)$, $\text{Finish} = \text{true}$.
  5. $\text{Need}_0 = (7, 4, 3) \le \text{Work}(10, 4, 7) \implies \text{Work} = (10, 4, 7) + (0, 1, 0) = (10, 5, 7)$, $\text{Finish} = \text{true}$.
  La sequenza sicura $\langle P_1, P_3, P_4, P_2, P_0 \rangle$ dimostra che lo stato è **sicuro**.

* **Richiesta di \\(P_1 = (1, 0, 2)\\)**:
  1. $(1, 0, 2) \le \text{Need}_1(1, 2, 2)$ (Vero).
  2. $(1, 0, 2) \le \text{Available}(3, 3, 2)$ (Vero).
  3. Stato simulato:
     * \\(\text{Available} = (3, 3, 2) - (1, 0, 2) = (2, 3, 0)\\)
     * \\(\text{Allocation}_1 = (2, 0, 0) + (1, 0, 2) = (3, 0, 2)\\)
     * \\(\text{Need}_1 = (1, 2, 2) - (1, 0, 2) = (0, 2, 0)\\)
  4. Il test di sicurezza identifica la sequenza sicura $\langle P_1, P_3, P_4, P_0, P_2 \rangle$. La richiesta viene **accolta immediatamente**.
* **Richieste successive**:
  * Richiesta di \\(P_4 = (3, 3, 0)\\): non può essere accolta poiché \\((3, 3, 0) > \text{Available}(2, 3, 0)\\).
  * Richiesta di \\(P_0 = (0, 2, 0)\\): sebbene \\((0, 2, 0) \le \text{Available}(2, 3, 0)\\), l'assegnazione provvisoria condurrebbe a uno stato non sicuro; la richiesta viene **sospesa**.

---

## 8.7 Rilevamento delle Situazioni di Stallo (Deadlock Detection)
Nei sistemi che non applicano né la prevenzione né l'evitamento, il sistema operativo deve implementare un sottosistema di rilevamento e un meccanismo di ripristino. Questo comporta un continuo overhead per la memorizzazione dei descrittori e l'esecuzione ciclica dell'algoritmo di verifica.

### 8.7.1 Istanza Singola di Ciascun Tipo di Risorsa
Quando tutte le risorse presentano una sola istanza, il grafo di assegnazione delle risorse può essere ridotto a un **grafo d'attesa** (**wait-for graph**):
* **Costruzione**: si eliminano i nodi risorsa e si collegano direttamente i thread. Un arco \\(T_i \to T_j\\) esiste nel grafo d'attesa se e solo se nel grafo di assegnazione esistono due archi \\(T_i \to R_q\\) e \\(R_q \to T_j\\) per una generica risorsa \\(R_q\\).
* **Criterio**: il sistema è in stallo se e solo se il grafo d'attesa contiene almeno un **ciclo**.
* **Complessità**: un algoritmo di ricerca dei cicli su grafi con \\(n\\) vertici richiede \\(O(n^2)\\) operazioni.
* **Strumenti applicativi**: lo strumento `deadlock_detector` del toolkit Linux BCC inserisce sonde (probe) su `pthread_mutex_lock()` e `unlock()` per costruire il grafo d'attesa a runtime e rilevare cicli. In Java, la presenza di stalli può essere verificata generando un dump dei thread (tramite `Ctrl-\` su Unix/Linux/macOS o `Ctrl-Break` su Windows).

### 8.7.2 Più Istanze di Ciascun Tipo di Risorsa
Per risorse a istanze multiple si utilizza un algoritmo che impiega matrici variabili nel tempo:
* `Available`: vettore di lunghezza \\(m\\) con le istanze libere.
* `Allocation`: matrice \\(n \times m\\) con le istanze attualmente possedute dai thread.
* `Request` (`Richieste`): matrice \\(n \times m\\) indicante le richieste attuali inevase. Se \\(\text{Request}[i, j] = k\\), il thread \\(T_i\\) è bloccato in attesa di \\(k\\) istanze di \\(R_j\\).

#### Algoritmo di Rilevamento
1. Siano `Work` (lunghezza $m$) e `Finish` (lunghezza $n$):
   $$\text{Work} = \text{Available}$$
   $$\text{Finish}[i] = \begin{cases} \text{true} & \text{se } \text{Allocation}_i == 0 \\ \text{false} & \text{altrimenti} \end{cases}, \quad \forall i \in \{0, 1, \dots, n-1\}$$
2. Cerca un indice $i$ tale che:
   * a) \\(\text{Finish}[i] == \text{false}\\)
   * b) \\(\text{Request}_i \le \text{Work}\\)
   Se non esiste, vai al passo 4.
3. Simula il rilascio ottimistico delle risorse da parte di $T_i$:
   $$\text{Work} = \text{Work} + \text{Allocation}_i$$
   $$\text{Finish}[i] = \text{true}$$
   Torna al passo 2.
4. Se $\text{Finish}[i] == \text{false}$ per qualche $i$ (\\(0 \le i < n\\)), il sistema è in una situazione di **stallo**, e tutti i thread con $\text{Finish}[i] == \text{false}$ sono in **deadlock**.

* **Ipotesi ottimistica**: l'algoritmo presume che un processo le cui richieste attuali possono essere soddisfatte non richiederà altre risorse, completerà il task e restituirà tutte le risorse possedute. Se tale previsione non si avvera, lo stallo verrà intercettato alla successiva invocazione.
* **Complessità computazionale**: \\(O(m \times n^2)\\) operazioni.

### 8.7.3 Uso dell'Algoritmo di Rilevamento
I parametri determinanti per stabilire la frequenza di esecuzione dell'algoritmo sono:
1. La frequenza presunta con cui si verificano gli stalli.
2. Il numero di thread che ne risulterebbero influenzati.

*Politiche di attivazione*:
* **A ogni richiesta non accordata immediatamente**: individua immediatamente il thread che ha chiuso la catena di stallo, ma impone un sovraccarico computazionale estremo.
* **A intervalli temporali definiti o su soglia di carico**: invocazione periodica (es. una volta ogni ora) oppure dinamica quando l'utilizzo della CPU scende sotto una certa soglia critica (es. \\(< 40\%\\)). Il congelamento progressivo dei thread in attesa riduce infatti il throughput e lascia inattiva la CPU. In questo caso non è possibile identificare quale specifico thread tra quelli nel ciclo abbia innescato lo stallo.
* **Nei DBMS**: i server di basi di dati eseguono periodicamente la ricerca di cicli nel wait-for graph delle transazioni concorrenti; al rilevamento, designano una transazione vittima e ne eseguono il rollback.

---

## 8.8 Ripristino da Situazioni di Stallo (Recovery from Deadlock)
Una volta accertata la presenza di uno stallo, la risoluzione può avvenire tramite intervento manuale dell'amministratore di sistema o attraverso protocolli automatici del sistema operativo basati su due strategie:

### 8.8.1 Terminazione di Processi e Thread (Process and Thread Termination)
Recupera le risorse terminando uno o più thread coinvolti nell'attesa circolare:
* **Terminazione di tutti i processi in stallo**: interrompe drasticamente il deadlock, ma comporta un elevato costo economico: tutti i calcoli parziali già elaborati dai processi vengono distrutti e dovranno essere riavviati da principio.
* **Terminazione incrementale (un processo alla volta)**: arresta un processo e riesegue l'algoritmo di rilevamento per verificare se il ciclo si è spezzato. Presenta un overhead notevole dovuto alla ripetuta esecuzione dell'algoritmo di rilevamento.
* **Effetti collaterali**: se il processo stava aggiornando un file o modificando strutture dati condivise protette da mutex, la terminazione forzata lascia i dati in uno stato incoerente e privo di garanzie di integrità.
* **Criteri per la selezione della vittima (minimizzazione del costo)**:
  1. Priorità relativa del processo.
  2. Tempo di elaborazione già trascorso e tempo ancora necessario al completamento.
  3. Quantità e tipologia di risorse allocate.
  4. Quantità di ulteriori risorse richieste per terminare.
  5. Numero di processi che risulterebbe necessario terminare.

### 8.8.2 Prelazione delle Risorse (Resource Preemption)
Consiste nel sottrarre progressivamente risorse ad alcuni processi per riassegnarle ad altri, finché la catena circolare non viene spezzata. Comporta tre problematiche cruciali:
1. **Selezione della vittima** (**Selecting a victim**): determinare l'ordine di prelazione delle risorse basandosi su parametri di costo (quantità di risorse possedute, tempo CPU consumato).
2. **Ristabilimento di un precedente stato sicuro** (**Rollback**): un processo privato di una risorsa necessaria non può continuare la normale esecuzione; deve essere riportato a uno stato sicuro precedente (**rollback**) e riavviato. 
   * **Rollback totale**: terminare e riavviare completamente il processo.
   * **Rollback parziale**: arretrare il processo solo fino al punto minimo necessario a sciogliere lo stallo (richiede il salvataggio continuo di informazioni di stato e checkpointing complessi).
3. **Attesa indefinita** (**Starvation**): se la selezione della vittima si basa esclusivamente sui costi, lo stesso processo a basso costo potrebbe essere sistematicamente selezionato come vittima e non terminare mai. **Soluzione**: includere il numero di rollback subiti all'interno della funzione di calcolo del costo della vittima, garantendo che un processo sia scelto solo per un numero finito e ridotto di volte.

---

## Tabelle Comparative del Capitolo

### Tabella 1: Confronto tra le Strategie Generali di Gestione dei Deadlock
| Strategia | Principio di Funzionamento | Vantaggi | Svantaggi / Costi | Utilizzo Reale |
| :--- | :--- | :--- | :--- | :--- |
| **Ignorare (Ostrich)** | Nessun controllo; suppone che il problema non si verifichi. | Overhead nullo a runtime; massima efficienza. | Rischio di blocco graduale del sistema; richiede riavvio manuale. | Sistemi operativi general-purpose (Linux, Windows, macOS). |
| **Prevenzione (Prevention)** | Invalida strutturalmente almeno 1 delle 4 condizioni di Coffman. | Garantisce matematicamente l'assenza di stallo. | Scarso utilizzo delle risorse; ridotta produttività (throughput). | Ordinamento gerarchico dei lock nei moduli kernel. |
| **Evitamento (Avoidance)** | Valuta dinamicamente ogni richiesta mantenendo il sistema in stato sicuro. | Maggiore flessibilità rispetto alla prevenzione. | Richiede conoscenza a priori dei massimi; overhead algoritmico. | Sistemi con requisiti rigidi e risorse note a priori. |
| **Rilevamento e Ripristino** | Consente lo stallo, lo rileva a runtime e applica recovery. | Elevata utilizzazione delle risorse fino al verificarsi dello stallo. | Overhead per rilevamento cicli; perdita di dati o rollback complessi. | DBMS transazionali (es. PostgreSQL, MySQL). |

### Tabella 2: Confronto tra gli Algoritmi per Evitare lo Stallo
| Caratteristica | RAG con Archi di Rivendicazione (Claim Edge) | Algoritmo del Banchiere (Banker's Algorithm) |
| :--- | :--- | :--- |
| **Istanze per Risorsa** | Singola istanza per tipo di risorsa. | Istanze multiple per tipo di risorsa. |
| **Struttura Dati Base** | Grafo orientato \\(G=(V, E)\\) con archi tratteggiati. | Vettori e matrici (`Available`, `Max`, `Allocation`, `Need`). |
| **Criterio di Assegnazione** | Assenza di cicli dopo conversione richiesta \\(\to\\) assegnazione. | Esistenza di una sequenza sicura tramite *Safety Algorithm*. |
| **Complessità Temporale** | \\(O(n^2)\\) | \\(O(m \times n^2)\\) |

---

## A) Concetti Chiave
1. **Stallo (Deadlock)**: condizione in cui ogni processo di un gruppo attende un evento causabile solo da un altro processo del gruppo.
2. **Stallo Attivo (Livelock)**: anomalia di liveness in cui i thread tentano continuamente un'azione fallimentare senza bloccarsi ma senza avanzare.
3. **Condizioni di Coffman**: quattro requisiti (mutua esclusione, possesso e attesa, no prelazione, attesa circolare) necessari simultaneamente per lo stallo.
4. **Grafo di Assegnazione delle Risorse (RAG)**: modello a grafo bipartito in cui i cicli sono condizione necessaria e sufficiente di stallo per risorse a singola istanza.
5. **Algoritmo dello Struzzo (Ostrich)**: approccio dei moderni SO che ignora gli stalli per massimizzare le prestazioni a fronte della rarità degli eventi.
6. **Prevenzione (Prevention)**: tecnica che vincola le richieste a livello di sistema per rendere impossibile una delle 4 condizioni di stallo.
7. **Ordinamento Totale delle Risorse**: unica prevenzione pratica che elimina l'attesa circolare imponendo $F(R_j) > F(R_i)$ per ogni richiesta.
8. **Stato Sicuro (Safe State)**: stato in cui esiste almeno una sequenza di esecuzione capace di completare tutti i processi senza causare stalli.
9. **Stato Non Sicuro (Unsafe State)**: stato che non garantisce l'assenza di stallo e che può degenerare in deadlock in funzione dello scheduling.
10. **Arco di Rivendicazione (Claim Edge)**: arco tratteggiato nel RAG che esprime la dichiarazione a priori di richieste future.
11. **Algoritmo del Banchiere**: schema per istanze multiple che garantisce l'evitamento simulando l'allocazione e verificando la sicurezza.
12. **Grafo d'Attesa (Wait-For Graph)**: variante ridotta del RAG per risorse a singola istanza usata nel rilevamento dei deadlock.
13. **Ipotesi Ottimistica del Rilevamento**: assunzione che i processi con richieste al momento soddisfacibili termineranno senza ulteriori richieste.
14. **Rollback**: procedura di ripristino che riporta un processo a uno stato sicuro precedente dopo la sottrazione forzata di risorse.
15. **Starvation da Ripristino**: rischio che un processo a basso costo venga selezionato indefinitamente come vittima durante la prelazione.

---

## B) Collegamenti con Altri Argomenti del Corso
* **Capitolo 2 (Chiamate di Sistema)**: le operazioni di richiesta, allocazione e rilascio delle risorse si basano su system call fondamentali (`request`/`release`, `open`/`close`, `allocate`/`free`).
* **Capitolo 3 (Processi e IPC)**: le situazioni di stallo non riguardano solo risorse hardware o lock, ma anche comunicazioni interprocesso (IPC) bloccanti e scambio messaggi su socket o pipe.
* **Capitolo 4 (Thread e Concorrenza)**: la programmazione multithread su architetture multicore amplifica la probabilità di stalli per la frequente contesa sui lock condivisi.
* **Capitolo 5 (Scheduling della CPU)**: l'interleaving dei thread determinato dallo scheduler condiziona la reale insorgenza dei deadlock nei programmi multithread. Inoltre, il calo dell'utilizzo della CPU causato dai processi bloccati è una metrica usata per attivare il rilevamento.
* **Capitoli 6 e 7 (Sincronizzazione e Problemi Classici)**: i deadlock rappresentano un fallimento delle proprietà di vitalità (liveness) introdotte nel Capitolo 6. Il problema dei filosofi a cena (**dining philosophers**) illustrato nel Capitolo 7 costituisce l'archetipo dello stallo su risorse condivise simmetriche.
* **Capitoli 13 e 14 (File System)**: i meccanismi di blocco dei file (**file locking**) condivisi tra più processi richiedono cautele per prevenire stalli tra processi in attesa su descrittori aperti.

---

## C) Possibili Domande d'Esame

### Domande Teoriche
1. Si definiscano formalmente le quattro condizioni necessarie di Coffman affinché si verifichi uno stallo e si dimostri per assurdo perché l'assegnazione di un ordinamento totale alle risorse elimina la possibilità di attesa circolare.
2. Qual è la differenza sostanziale tra uno **stato sicuro** e uno **stato non sicuro**? Uno stato non sicuro coincide necessariamente con una situazione di stallo? Si argomenti la risposta con l'ausilio di un diagramma di stato.
3. Si illustri la differenza operativa tra un algoritmo di **prevenzione dello stallo** (Deadlock Prevention) e un algoritmo per **evitare lo stallo** (Deadlock Avoidance), confrontandone l'impatto sull'utilizzo delle risorse del sistema.
4. Si descriva la derivazione e l'uso del **grafo d'attesa** (Wait-For Graph) per il rilevamento delle situazioni di stallo a singola istanza, specificando la complessità computazionale della ricerca dei cicli.
5. Nelle strategie di ripristino mediante **prelazione delle risorse**, quali sono le problematiche di *selezione della vittima*, *rollback* e *starvation*, e quale tecnica si adotta per evitare che un processo sia penalizzato indefinitamente?

### Esercizi Tipo (Senza Soluzione)

#### Esercizio 1: Algoritmo del Banchiere (Deadlock Avoidance)
Si consideri un sistema informatico con 5 processi (\\(T_0, T_1, T_2, T_3, T_4\\)) e 4 tipi di risorse (\\(A, B, C, D\\)). All'istante di tempo $t_0$, la matrice delle risorse allocate (`Allocation`), la matrice delle richieste massime (`Max`) e il vettore delle risorse disponibili (`Available`) sono definiti come segue:

$$\text{Allocation} = \begin{pmatrix} 0 & 0 & 1 & 2 \\ 1 & 0 & 0 & 0 \\ 1 & 3 & 5 & 4 \\ 0 & 6 & 3 & 2 \\ 0 & 0 & 1 & 4 \end{pmatrix}, \quad \text{Max} = \begin{pmatrix} 0 & 0 & 1 & 2 \\ 1 & 7 & 5 & 0 \\ 2 & 3 & 5 & 6 \\ 0 & 6 & 5 & 2 \\ 0 & 6 & 5 & 6 \end{pmatrix}, \quad \text{Available} = \begin{pmatrix} 1 & 5 & 2 & 0 \end{pmatrix}$$

1. Calcolare la matrice del fabbisogno residuo `Need`.
2. Verificare formalmente se il sistema si trova in uno stato sicuro applicando il *Safety Algorithm*, identificando una sequenza sicura completa.
3. Supponendo che giunga una richiesta $\text{Request}_1 = (0, 4, 2, 0)$ da parte del processo $T_1$, determinare se la richiesta possa essere soddisfatta immediatamente o se il processo debba attendere, motivando la risposta attraverso la simulazione dell'allocazione.

#### Esercizio 2: Rilevamento dello Stallo per Istanze Multiple
Si consideri un sistema composto da 5 processi (\\(P_0, P_1, P_2, P_3, P_4\\)) e 3 tipi di risorsa (\\(A, B, C\\)), con disponibilità iniziale $\text{Available} = (0, 0, 0)$.
Le matrici di allocazione attuale e delle richieste inevase sono:

$$\text{Allocation} = \begin{pmatrix} 0 & 1 & 0 \\ 2 & 0 & 0 \\ 3 & 0 & 3 \\ 2 & 1 & 1 \\ 0 & 0 & 2 \end{pmatrix}, \quad \text{Request} = \begin{pmatrix} 0 & 0 & 0 \\ 2 & 0 & 2 \\ 0 & 0 & 1 \\ 1 & 0 & 0 \\ 0 & 0 & 2 \end{pmatrix}$$

Applicare l'algoritmo di rilevamento degli stalli per istanze multiple: determinare se il sistema si trova in stallo e identificare l'insieme esatto dei processi bloccati.

#### Esercizio 3: Analisi di Grafi di Assegnazione delle Risorse
Dato un grafo di assegnazione delle risorse caratterizzato da:
* Processi: \\(T = \{T_1, T_2, T_3\}\\)
* Risorse: \\(R = \{R_1, R_2, R_3, R_4\}\\) con istanze \\(R_1(1), R_2(2), R_3(1), R_4(3)\\)
* Insieme degli archi: \\(E = \{T_1 \to R_1, \; T_2 \to R_3, \; R_1 \to T_2, \; R_2 \to T_2, \; R_2 \to T_1, \; R_3 \to T_3\}\\)

Se il processo $T_3$ richiede un'istanza della risorsa $R_2$ (\\(T_3 \to R_2\\)):
1. Disegnare formalmente il grafo RAG risultante.
2. Verificare se nel sistema compare un ciclo e se tale ciclo configura o meno uno stallo per i processi coinvolti.
