# CAPITOLO 5: Scheduling della CPU, dei Processi e dei Thread

## 5.1 Concetti fondamentali (Basic Concepts)

Lo **scheduling della CPU** (CPU scheduling) costituisce il fondamento dei moderni sistemi operativi multiprogrammati. L'obiettivo primario della **multiprogrammazione** (multiprogramming) consiste nell'avere sempre un processo in esecuzione su ciascun core di elaborazione, in modo da massimizzare l'**utilizzo della CPU** (CPU utilization). In presenza di un singolo core di elaborazione, solo un processo alla volta può essere eseguito; gli altri devono attendere che la risorsa si liberi. Quando un processo è costretto ad attendere il completamento di un evento (tipicamente una richiesta di I/O), il sistema operativo sottrae la CPU a tale processo per riassegnarla a un altro pronto all'elaborazione. Nei sistemi multicore questo principio si estende a tutti i core disponibili.

---

### 5.1.1 Ciclicità delle fasi d'elaborazione e di I/O (CPU–I/O Burst Cycle)

Il funzionamento e l'efficacia dello scheduling della CPU poggiano su una proprietà fondamentale dell'esecuzione dei processi: il **ciclo di burst CPU-I/O** (CPU–I/O burst cycle). L'attività di un processo alterna sistematicamente due fasi:
1. Una **sequenza di operazioni della CPU** o **burst della CPU** (CPU burst), in cui il processo esegue istruzioni computazionali (istruzioni di carico, memorizzazione, addizione, lettura in memoria).
2. Una **sequenza di operazioni di I/O** o **burst di I/O** (I/O burst), in cui il processo rimane in attesa del trasferimento dati da/verso un dispositivo periferico.

L'esecuzione ha sempre inizio con un CPU burst, seguito da un I/O burst, poi un altro CPU burst, e così via in modo ciclico, fino a concludersi con una richiesta di sistema per la terminazione del processo.

La durata dei CPU burst è stata ampiamente misurata sperimentalmente. Sebbene i valori specifici dipendano dal singolo programma e dall'architettura, la curva di frequenza presenta un andamento caratteristico di tipo esponenziale o iperesponenziale:
* **Frequenza elevata di CPU burst brevi**.
* **Frequenza ridotta di CPU burst molto lunghi**.

Sulla base di tale andamento si distinguono due categorie di programmi:
* **Programmi con prevalenza di I/O** (I/O-bound programs): caratterizzati da una moltitudine di CPU burst di brevissima durata alternati a frequenti attese di I/O.
* **Programmi con prevalenza di elaborazione** (CPU-bound programs): caratterizzati da un numero esiguo di CPU burst, ciascuno di durata temporale considerevole.

---

### 5.1.2 Scheduler della CPU (CPU Scheduler)

Ogniqualvolta la CPU passa a uno stato di inattività, il sistema operativo deve selezionare un processo dalla memoria per assegnargli il processore. Questo compito è svolto dallo **scheduler a breve termine** (short-term scheduler), comunemente designato come **scheduler della CPU** (CPU scheduler).

* **Struttura dati coinvolta:** Lo scheduler seleziona il processo da eseguire prelevandolo dalla **coda dei processi pronti** (ready queue). Gli elementi che compongono tale coda non sono i corpi di programma, bensì i puntatori ai relativi **blocchi di controllo del processo** (Process Control Block, PCB).
* **Organizzazione della coda:** La ready queue non deve necessariamente essere una struttura FIFO (First-In, First-Out); a seconda della politica adottata, può essere strutturata come lista non ordinata, coda a priorità, albero binario (es. albero rosso-nero) o vettore di code.

---

### 5.1.3 Scheduling con e senza prelazione (Preemptive and Nonpreemptive Scheduling)

Le decisioni relative all'assegnazione e al rilascio della CPU avvengono in corrispondenza di quattro specifiche transizioni di stato del processo:
1. **Da esecuzione ad attesa** (running $\rightarrow$ waiting): il processo richiede un'operazione di I/O bloccante o invoca una chiamata di sincronizzazione come `wait()`.
2. **Da esecuzione a pronto** (running $\rightarrow$ ready): si verifica un'interruzione esterna (ad esempio l'interruzione periodica del timer di sistema).
3. **Da attesa a pronto** (waiting $\rightarrow$ ready): si verifica il completamento di un'operazione di I/O o l'occorrenza di un segnale atteso.
4. **Terminazione** (termination): il processo completa la sua esecuzione ed esce dal sistema.

In base alle circostanze in cui il sistema interviene per riallocare la CPU, si distinguono due schemi architetturali:

1. **Scheduling senza prelazione** o **cooperativo** (nonpreemptive / cooperative scheduling):
   * Si applica **esclusivamente** nelle circostanze 1 e 4.
   * Una volta allocata la CPU a un processo, quest'ultimo la trattiene ininterrottamente fino al rilascio volontario (per attesa I/O o per terminazione). Non vi è scelta per lo scheduler: deve subentrare un nuovo processo.
   * *Criticità:* Se un processo entra in un ciclo infinito o richiede tempi di computazione spropositati senza compiere I/O, monopolizza la macchina degradando le prestazioni dell'intero sistema.
2. **Scheduling con prelazione** (preemptive scheduling):
   * Si applica nelle circostanze 2 e 3 (e integra le circostanze 1 e 4).
   * La CPU può essere revocata forzatamente a un processo in esecuzione a favore di un altro processo (ad esempio di priorità più elevata o al termine del quanto temporale).
   * Tutti i moderni sistemi operativi general-purpose (Windows, macOS, Linux, UNIX) implementano algoritmi con prelazione.
   * *Criticità:* La prelazione introduce il rischio concreto di **corse critiche** (race conditions) quando due o più processi condividono dati. Se un processo subisce prelazione mentre sta aggiornando una struttura dati condivisa nel kernel o nello spazio utente, il processo subentrante potrebbe leggere o manipolare dati in uno stato incoerente, richiedendo complessi meccanismi di sincronizzazione (lock, semafori, sezioni critiche).

---

### 5.1.4 Dispatcher (Dispatcher)

Il **dispatcher** (dispatcher) è il componente di basso livello del sistema operativo responsabile dell'effettivo passaggio del controllo della CPU al processo selezionato dallo scheduler a breve termine. 

#### Funzionamento passo per passo
A ogni invocazione, il dispatcher esegue in sequenza:
1. **Cambio di contesto** (context switch): salvataggio dello stato dei registri (incluso il program counter) nel PCB del processo uscente e ripristino dello stato dal PCB del processo entrante.
2. **Passaggio alla modalità utente** (user mode): commutazione del bit di modalità della CPU da kernel mode a user mode.
3. **Salto all'istruzione corretta**: caricamento dell'indirizzo di ripartenza nel registro Program Counter per riavviare il programma utente.

```
                 +-----------------------+
                 |  P0 in esecuzione     |
                 +-----------+-----------+
                             |
                             v
                 +-----------------------+
                 | Salvataggio stato     |
                 | nel PCB_0             |
                 +-----------+-----------+
                             |
      Latenza                |
    di Dispatch              v
                 +-----------------------+
                 | Ripristino stato      |
                 | dal PCB_1             |
                 +-----------+-----------+
                             |
                             v
                 +-----------------------+
                 |  P1 in esecuzione     |
                 +-----------------------+
```

* **Latenza di dispatch** (dispatch latency): Rappresenta l'intervallo di tempo necessario al dispatcher per fermare l'esecuzione di un processo e avviarne un altro. Poiché questa routine viene eseguita a ogni context switch, deve essere ottimizzata per risultare minima, costituendo puro overhead per la computazione utile.
* **Monitoraggio:** Nei sistemi Linux il tasso di cambi di contesto a livello di sistema può essere monitorato tramite l'utility `vmstat` (es. `vmstat 1 3`).

---

## 5.2 Criteri di scheduling (Scheduling Criteria)

Differenti algoritmi di scheduling favoriscono differenti classi di processi. Per confrontare e valutare le prestazioni degli algoritmi sono definiti cinque criteri quantitativi fondamentali:

1. **Utilizzo della CPU** (CPU utilization): Percentuale di tempo in cui la CPU è attivamente impegnata nell'elaborazione di computazioni utili. Varia teoricamente tra lo 0% e il 100%; nei sistemi reali a regime varia tipicamente tra il 40% (carico leggero) e il 90% (carico pesante). Può essere monitorato con comandi quali `top`.
2. **Produttività** (throughput): Numero di processi completati per unità di tempo. Può variare da 1 processo all'ora per lunghe elaborazioni scientifiche batch, fino a decine o centinaia di processi/transazioni al secondo per task brevi.
3. **Tempo di completamento** (turnaround time): Intervallo temporale totale compreso tra l'istante di sottomissione del processo e il suo definitivo completamento. È pari alla somma di tutti i tempi spesi: nell'attesa dell'ingresso in memoria centrale, nella ready queue, in esecuzione effettiva sulla CPU e nelle operazioni di I/O.
4. **Tempo di attesa** (waiting time): Somma complessiva di tutti gli intervalli di tempo trascorsi dal processo all'interno della ready queue in attesa di ottenere la CPU. Si noti che lo scheduling influisce direttamente solo su questa metrica, non modificando la durata del burst di calcolo né la velocità dei dispositivi di I/O.
5. **Tempo di risposta** (response time): Intervallo temporale compreso tra l'emissione di una richiesta da parte dell'utente e la produzione della **prima risposta** da parte del processo. Questo criterio è vitale nei sistemi interattivi time-sharing, dove un processo può continuare a computare in background mentre i primi risultati parziali vengono già inviati all'output.

#### Obiettivi di ottimizzazione
La progettazione di un algoritmo di scheduling persegue l'ottimizzazione simultanea dei suddetti parametri, cercando di conseguire:
* **Massimizzazione** di: Utilizzo della CPU e Throughput.
* **Minimizzazione** di: Turnaround time, Waiting time e Response time.

Nella prassi didattica e analitica, la misura convenzionale di confronto adottata per valutare l'efficienza degli algoritmi elementari è il **tempo medio di attesa** (average waiting time).

---

## 5.3 Algoritmi di scheduling (Scheduling Algorithms)

### 5.3.1 Scheduling in ordine d'arrivo (First-Come, First-Served - FCFS)

* **Scopo e principio:** È l'algoritmo concettualmente più elementare: alloca la CPU al processo che la richiede per primo.
* **Funzionamento:** La politica è rigidamente **senza prelazione** (nonpreemptive). Quando un processo richiede l'uso della CPU, il suo PCB viene accodato; non appena il processore torna libero, viene assegnato al processo in testa, il quale lo trattiene fino al completamento del suo CPU burst o a una richiesta di I/O.
* **Strutture dati:** Viene implementato mediante una classica **coda FIFO** (First-In, First-Out). L'inserimento del PCB avviene in coda (tail) con complessità $O(1)$, l'estrazione avviene dalla testa (head) con complessità $O(1)$.
* **Vantaggi:** Estrema semplicità implementativa e determinismo.
* **Svantaggi e anomalie:** Il tempo medio di attesa varia fortemente in base all'ordine di arrivo dei processi ed è generalmente elevato. Soffre in modo critico dell'**effetto convoglio** (convoy effect): se un processo con prevalenza di calcolo (CPU-bound) occupa la CPU per un lungo periodo, tutti i processi con prevalenza di I/O (I/O-bound) con burst brevissimi rimangono bloccati in coda, lasciando i dispositivi di I/O completamente inattivi e riducendo il throughput globale del sistema.

#### Esempio numerico ed effetto convoglio
Si considerino tre processi $P_1, P_2, P_3$ che si presentano al tempo $t=0$ con le seguenti durate di burst:

| Processo | Durata del CPU Burst (ms) |
| :---: | :---: |
| $P_1$ | 24 |
| $P_2$ | 3 |
| $P_3$ | 3 |

##### Caso A: Ordine di arrivo $P_1, P_2, P_3$
Diagramma di Gantt:
```
+------------------------------------+-------+-------+
|                 P1                 |  P2   |  P3   |
+------------------------------------+-------+-------+
0                                   24      27      30
```
* Tempi di attesa: $P_1 = 0\text{ ms}$, $P_2 = 24\text{ ms}$, $P_3 = 27\text{ ms}$.
* **Tempo medio di attesa:** $\frac{0 + 24 + 27}{3} = \frac{51}{3} = 17\text{ ms}$.

##### Caso B: Ordine di arrivo $P_2, P_3, P_1$ (processi brevi anticipati)
Diagramma di Gantt:
```
+-------+-------+------------------------------------+
|  P2   |  P3   |                 P1                 |
+-------+-------+------------------------------------+
0       3       6                                   30
```
* Tempi di attesa: $P_2 = 0\text{ ms}$, $P_3 = 3\text{ ms}$, $P_1 = 6\text{ ms}$.
* **Tempo medio di attesa:** $\frac{0 + 3 + 6}{3} = \frac{9}{3} = 3\text{ ms}$.

Il semplice riordino riduce il tempo medio di attesa da $17\text{ ms}$ a $3\text{ ms}$, dimostrando l'impatto deleterio dell'effetto convoglio.

---

### 5.3.2 Scheduling per brevità (Shortest-Job-First - SJF)

* **Scopo e principio:** Assegna la CPU al processo che possiede il CPU burst successivo di lunghezza minima. A parità di burst, si ricorre al criterio FCFS per rompere la parità. Formalmente, il termine più accurato è *shortest-next-CPU-burst*, poiché l'algoritmo valuta la singola sequenza successiva e non la durata vitale complessiva del processo.
* **Ottimalità teorica:** È dimostrato che l'algoritmo SJF è **ottimale** nel minimizzare il tempo medio di attesa per un dato insieme statico di processi. Anticipare un processo breve rispetto a uno lungo riduce l'attesa del processo breve di una quantità superiore rispetto all'aumento subito dal processo lungo.
* **Strutture dati:** Coda con priorità ordinata in base alla durata del CPU burst (gestibile con heap binario con inserimento $O(\log n)$ ed estrazione $O(1)$).

#### Esempio numerico (SJF senza prelazione)
Si consideri il seguente insieme di processi con arrivo al tempo $t=0$:

| Processo | Durata del Burst (ms) |
| :---: | :---: |
| $P_1$ | 6 |
| $P_2$ | 8 |
| $P_3$ | 7 |
| $P_4$ | 3 |

Ordinamento in base al burst minimo: $P_4 (3) \rightarrow P_1 (6) \rightarrow P_3 (7) \rightarrow P_2 (8)$.
Diagramma di Gantt:
```
+-------+--------------+------------------+--------------------+
|  P4   |      P1      |        P3        |         P2         |
+-------+--------------+------------------+--------------------+
0       3              9                 16                   24
```
* Tempi di attesa: $P_4 = 0\text{ ms}$, $P_1 = 3\text{ ms}$, $P_3 = 9\text{ ms}$, $P_2 = 16\text{ ms}$.
* **Tempo medio di attesa:** $\frac{0 + 3 + 9 + 16}{4} = \frac{28}{4} = 7\text{ ms}$ (rispetto ai $10{,}25\text{ ms}$ che si otterrebbero con FCFS nell'ordine $P_1, P_2, P_3, P_4$).

#### Predizione dei burst futuri mediante media esponenziale
Sui sistemi reali a breve termine è impossibile conoscere deterministicamente a priori la durata del prossimo CPU burst. SJF viene pertanto approssimato predicendone il valore sulla base del comportamento storico recente tramite la tecnica della **media esponenziale** (exponential average):

$$\tau_{n+1} = \alpha t_n + (1 - \alpha)\tau_n$$

*Significato rigoroso dei simboli:*
* $t_n$: durata effettiva dell'$n$-esimo CPU burst appena concluso (rappresenta l'informazione storica più recente).
* $\tau_{n+1}$: valore predetto per il successivo $(n+1)$-esimo CPU burst.
* $\tau_n$: valore predetto per l'$n$-esimo CPU burst (sintesi della storia passata).
* $\alpha$: fattore di smorzamento/peso relativo, con vincolo $0 \le \alpha \le 1$.

Sviluppo matematico per sostituzioni successive:
$$\tau_{n+1} = \alpha t_n + (1-\alpha)\alpha t_{n-1} + \dots + (1-\alpha)^j \alpha t_{n-j} + \dots + (1-\alpha)^{n+1}\tau_0$$

Poiché $\alpha \le 1$ e $(1-\alpha) < 1$, il peso $(1-\alpha)^j \alpha$ decresce esponenzialmente per i burst più remoti nel tempo.
* **Casi limite del parametro $\alpha$:**
  * Se $\alpha = 0$: $\tau_{n+1} = \tau_n$. La storia recente viene ignorata, la stima rimane costante.
  * Se $\alpha = 1$: $\tau_{n+1} = t_n$. Conta esclusivamente l'ultimo burst misurato; la storia passata è considerata irrilevante.
  * Valore tipico: $\alpha = 1/2 = 0{,}5$, che bilancia equamente storia recente e passato consolidato.

#### Versione con prelazione: Shortest-Remaining-Time-First (SRTF)
Quando un nuovo processo giunge nella ready queue mentre un altro è in esecuzione, il suo burst residuo potrebbe essere inferiore al tempo restante del processo attivo.
* **SJF con prelazione (SRTF):** Sottrae forzatamente la CPU al processo corrente per assegnarla al nuovo arrivato.
* **SJF senza prelazione:** Consente al processo in corso di terminare il proprio burst prima di rivalutare la coda.

##### Esempio comparativo SRTF
Si considerino i seguenti processi con tempi di arrivo disgiunti:
* $P_1$: Arrivo = $0\text{ ms}$, Burst = $8\text{ ms}$
* $P_2$: Arrivo = $1\text{ ms}$, Burst = $4\text{ ms}$
* $P_3$: Arrivo = $2\text{ ms}$, Burst = $9\text{ ms}$
* $P_4$: Arrivo = $3\text{ ms}$, Burst = $5\text{ ms}$

Diagramma di Gantt SRTF:
```
+---+-------+-------+--------------+------------------+
|P1 |  P2   |  P4   |      P1      |        P3        |
+---+-------+-------+--------------+------------------+
0   1       5      10             17                 26
```
1. A $t=0$: parte $P_1$ (unico presente).
2. A $t=1$: arriva $P_2$ con burst 4. A $P_1$ restano $8-1=7\text{ ms}$. Poiché $4 < 7$, avviene prelazione. $P_2$ ottiene la CPU.
3. A $t=2$: arriva $P_3$ (burst 9). A $P_2$ restano 3 ms ($3 < 9$), $P_2$ continua.
4. A $t=3$: arriva $P_4$ (burst 5). A $P_2$ restano 2 ms ($2 < 5$), $P_2$ continua.
5. A $t=5$: $P_2$ termina. Pronti: $P_4 (5)$, $P_1 (7)$, $P_3 (9)$. Minimo è $P_4$, che gira da 5 a 10.
6. A $t=10$: $P_4$ termina. Pronti: $P_1 (7)$, $P_3 (9)$. Gira $P_1$ da 10 a 17.
7. A $t=17$: $P_1$ termina. Gira $P_3$ da 17 a 26.

Calcolo dei tempi di attesa:
* $P_1$: attende da 1 a 10 $\rightarrow 10 - 1 = 9\text{ ms}$.
* $P_2$: attende da 1 a 1 $\rightarrow 1 - 1 = 0\text{ ms}$.
* $P_4$: arriva a 3, eseguito a 5 $\rightarrow 5 - 3 = 2\text{ ms}$.
* $P_3$: arriva a 2, eseguito a 17 $\rightarrow 17 - 2 = 15\text{ ms}$.
* **Tempo medio di attesa:** $\frac{9 + 0 + 2 + 15}{4} = \frac{26}{4} = 6{,}5\text{ ms}$.

*Svantaggio critico di SJF/SRTF:* **Starvation** (attesa indefinita) dei processi con burst lunghi in caso di flusso continuo di processi brevi.

---

### 5.3.3 Scheduling circolare (Round-Robin - RR)

* **Scopo e principio:** Concepito appositamente per i sistemi interattivi e time-sharing, garantisce un'equa ripartizione della CPU e un eccellente tempo di risposta.
* **Funzionamento:** È un algoritmo **con prelazione** analogo a FCFS, ma dotato di preemption temporale. A ogni processo viene assegnata una porzione fissa di tempo di CPU denominata **quanto di tempo** o **frazione di tempo** (time quantum / time slice), generalmente compresa tra $10$ e $100\text{ millisecondi}$. Lo scheduler scorre la coda: se il processo termina o si blocca prima della scadenza del quanto, rilascia la CPU; se allo scadere del quanto il processo è ancora in esecuzione, il timer hardware genera un'interruzione, il sistema compie un context switch e il processo uscente viene reinserito in coda.
* **Strutture dati:** **Coda circolare FIFO** di PCB. I nuovi processi o quelli prelazionati vengono accodati in fondo; le estrazioni avvengono in testa.
* **Garanzie temporali formali:**
  Dati $n$ processi nella ready queue e un quanto $q$:
  * Ciascun processo riceve $1/n$ del tempo totale di CPU in porzioni massime di $q$.
  * **Tempo massimo di attesa prima del quanto successivo:** Nessun processo attende più di:
    $$(n - 1) \times q$$

#### Esempio numerico Round-Robin
Processi: $P_1$ (24 ms), $P_2$ (3 ms), $P_3$ (3 ms) arrivati a $t=0$, con quanto $q = 4\text{ ms}$:

Diagramma di Gantt:
```
+-------+-------+-------+-------+-------+-------+-------+-------+
|  P1   |  P2   |  P3   |  P1   |  P1   |  P1   |  P1   |  P1   |
+-------+-------+-------+-------+-------+-------+-------+-------+
0       4       7      10      14      18      22      26      30
```
* $P_1$ riceve i primi 4 ms (residuo 20);
* $P_2$ viene eseguito per 3 ms (termina a $t=7$);
* $P_3$ viene eseguito per 3 ms (termina a $t=10$);
* $P_1$ esegue i restanti 20 ms in blocchi da 4 ms fino a $t=30$.

*Tempi di attesa:*
* $P_1$: attende l'intervallo $\rightarrow 10 - 4 = 6\text{ ms}$.
* $P_2$: attende l'intervallo $\rightarrow 4\text{ ms}$.
* $P_3$: attende l'intervallo $\rightarrow 7\text{ ms}$.
* **Tempo medio di attesa:** $\frac{6 + 4 + 7}{3} = \frac{17}{3} \approx 5{,}66\text{ ms}$.

#### Relazione tra dimensione del quanto e cambio di contesto
Le prestazioni di RR dipendono criticamente dalla scelta del quanto $q$:
* **Se $q \rightarrow \infty$:** RR degenera esattamente in **FCFS**.
* **Se $q$ è eccessivamente piccolo:** L'overhead dovuto ai continui context switch (tipicamente $< 10\ \mu\text{s}$) degrada l'efficienza complessiva.

*Esempio del testo su processo singolo con burst = 10 ms:*
1. Con $q = 12$: 0 context switch (termina entro il quanto).
2. Con $q = 6$: 1 context switch (subisce 1 prelazione a $t=6$).
3. Con $q = 1$: 9 context switch (enorme dispersione di cicli).

```
Process time = 10 ms
Quantum = 12  |------------------------------| (0 switch)
Quantum = 6   |---------------|--------------| (1 switch)
Quantum = 1   |-|-|-|-|-|-|-|-|-|-|            (9 switch)
```

* **Regola empirica:** Circa l'**80% dei CPU burst** deve risultare più breve della dimensione del quanto $q$.

---

### 5.3.4 Scheduling con priorità (Priority Scheduling)

* **Scopo e principio:** Associa a ciascun processo un valore numerico di priorità; la CPU viene allocata al processo dotato della **priorità più elevata**.
* **Convenzione numerica:** Nei sistemi operativi tradizionali (e nelle trattazioni teoriche del testo) si adotta convenzionalmente la regola per cui a **valore numerico intero minore corrisponde priorità maggiore** (es. in UNIX/Linux range nice da -20 a 19; su Windows e Solaris, come vedremo, le scale sono invece crescenti).
* **Varianti:**
  * **Con prelazione:** Se un processo giunge con priorità strettamente maggiore di quello in esecuzione, il processo corrente viene interrotto e retrocesso nella ready queue.
  * **Senza prelazione:** Il nuovo processo ad alta priorità viene collocato semplicemente in testa alla coda pronti, attendendo il rilascio spontaneo.
* **Relazione con SJF:** L'algoritmo SJF è un caso particolare di Priority Scheduling, dove la priorità associata $p$ è pari all'inverso del prossimo CPU burst predetto ($p = 1/\tau_{n+1}$).

#### Esempio numerico (Priority Scheduling senza prelazione)
Processi arrivati a $t=0$ (priorità: intero più basso = priorità più alta):

| Processo | Burst (ms) | Priorità |
| :---: | :---: | :---: |
| $P_1$ | 10 | 3 |
| $P_2$ | 1 | 1 |
| $P_3$ | 2 | 4 |
| $P_4$ | 1 | 5 |
| $P_5$ | 5 | 2 |

Ordine di esecuzione: $P_2 (\text{prio } 1) \rightarrow P_5 (\text{prio } 2) \rightarrow P_1 (\text{prio } 3) \rightarrow P_3 (\text{prio } 4) \rightarrow P_4 (\text{prio } 5)$.
Diagramma di Gantt:
```
+---+---------------+--------------------+-------+---+
|P2 |      P5       |         P1         |  P3   |P4 |
+---+---------------+--------------------+-------+---+
0   1               6                   16      18  19
```
* Tempi di attesa: $P_2=0$, $P_5=1$, $P_1=6$, $P_3=16$, $P_4=18$.
* **Tempo medio di attesa:** $\frac{0 + 1 + 6 + 16 + 18}{5} = \frac{41}{5} = 8{,}2\text{ ms}$.

#### Anomalie e soluzioni: Starvation e Aging
* **Problema dell'attesa indefinita o fame** (starvation / indefinite blocking): Un flusso continuo di processi ad alta priorità può impedire indefinitamente l'accesso alla CPU da parte di processi a bassa priorità. Il testo riporta il celebre aneddoto dell'IBM 7094 del MIT, dove al momento dello spegnimento nel 1973 fu trovato un processo sottomesso nel 1967 che non era mai stato mandato in esecuzione.
* **Soluzione - Invecchiamento** (aging): Incremento graduale e progressivo della priorità dei processi che stazionano nella ready queue da lungo tempo. Ad esempio, se le priorità variano da 127 (minima) a 0 (massima), incrementando la priorità di 1 unità al secondo, un processo con priorità 127 raggiungerà la priorità 0 in circa due minuti.

---

### 5.3.5 Scheduling a code multilivello (Multilevel Queue Scheduling)

* **Scopo e problema:** Con un'unica ready queue, individuare il processo a priorità più alta richiede ricerche $O(n)$ oppure complesse strutture dati ad albero. Inoltre, i processi presentano requisiti eterogenei che richiedono tempi di risposta differenti.
* **Funzionamento:** La ready queue viene partizionata fisicamente in più code distinte, ciascuna associata a una specifica classe di processi o a un intervallo di priorità:
  1. Processi in tempo reale (massima priorità).
  2. Processi di sistema.
  3. Processi interattivi (foreground).
  4. Processi batch (background, priorità minima).
* **Algoritmi intra-coda e inter-coda:**
  * **Intra-coda:** Ogni singola coda può adottare un proprio algoritmo indipendente (es. Round-Robin per i processi interattivi per favorire la reattività; FCFS per i processi batch).
  * **Inter-coda:** La selezione tra le code è tipicamente a **priorità fissa con prelazione** (nessun processo nella coda $i$ può essere eseguito se vi sono processi nelle code da $0$ a $i-1$) oppure a **ripartizione della porzione di tempo** (time-slice) tra le code (es. Coda foreground riceve l'80% del tempo CPU in RR, Coda background riceve il 20% in FCFS).
* **Limite strutturale:** Assegnazione statica e rigida: i processi entrano in una classe e non possono mai abbandonarla, esponendo le code inferiori a starvation.

```
Priorità Alta   +-------------------------------+  Algoritmo dedicato
                |    Processi Real-Time         |  (es. Priorità fissa)
                +-------------------------------+
                |    Processi di Sistema        |
                +-------------------------------+
                |    Processi Interattivi       |  (es. Round-Robin)
                +-------------------------------+
Priorità Bassa  |    Processi Batch             |  (es. FCFS)
                +-------------------------------+
```

---

### 5.3.6 Scheduling a code multilivello con retroazione (Multilevel Feedback Queue)

* **Scopo e problema:** Supera la rigidità delle code multilivello consentendo la migrazione dinamica dei processi tra le code. L'obiettivo è separare automaticamente i processi in base alle caratteristiche dei loro CPU burst.
* **Funzionamento passo per passo:**
  1. Se un processo utilizza troppa CPU (computazionalmente pesante), viene retrocesso a una coda con priorità inferiore (penalizzazione).
  2. Se un processo attende troppo a lungo in una coda a bassa priorità (rischio starvation), viene promosso a una coda con priorità superiore mediante **aging**.
  3. I processi I/O-bound e interattivi permangono naturalmente nei livelli a priorità elevata, poiché liberano spontaneamente la CPU prima che scada il quanto.

#### Esempio del testo: configurazione a tre code
* **Coda 0:** Round-Robin con quanto $q = 8\text{ ms}$.
* **Coda 1:** Round-Robin con quanto $q = 16\text{ ms}$.
* **Coda 2:** FCFS.

```
Nuovo processo ---> [ Coda 0: RR, q = 8 ms ] --------> Terminato
                           | (quanto esaurito)
                           v
                    [ Coda 1: RR, q = 16 ms ] -------> Terminato
                           | (quanto esaurito)
                           v
                    [ Coda 2: FCFS          ] -------> Terminato
```

*Dinamica operativa:*
Un nuovo processo entra in Coda 0 e riceve fino a 8 ms di CPU. Se non termina, subisce prelazione e viene inserito in Coda 1. In Coda 1 riceve fino a 16 ms aggiuntivi. Se consuma anche questo secondo quanto, viene retrocesso nella Coda 2, dove viene servito secondo la politica FCFS solo quando le code 0 e 1 sono completamente vuote.

* **Parametri che definiscono uno scheduler a code con retroazione:**
  1. Il numero di code.
  2. L'algoritmo di scheduling per ogni coda.
  3. Il metodo impiegato per determinare la retrocessione (downgrade) a una coda inferiore.
  4. Il metodo impiegato per determinare la promozione (upgrade / aging) a una coda superiore.
  5. Il metodo per determinare a quale coda assegnare un processo all'atto dell'ingresso.

È il meccanismo più generale e configurabile, ma presenta il più alto **carico di scheduling** (scheduling overhead) per il sistema operativo.

---

### Tabella comparativa degli algoritmi di scheduling della CPU (Sezione 5.3)

| Algoritmo | Politica | Struttura Dati | Vantaggi Principali | Svantaggi e Criticità | Starvation Possibile? | Complessità Selezione |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **FCFS** | Senza prelazione | Coda FIFO | Semplicità, basso overhead | Tempo medio di attesa elevato; effetto convoglio | No | $O(1)$ |
| **SJF / SRTF** | Senza prelazione (SJF) / Con prelazione (SRTF) | Heap / Coda a priorità | Minimizza il tempo medio di attesa (ottimale) | Impossibile conoscere i burst futuri (richiede predizione esponenziale) | Sì (per processi lunghi) | $O(1)$ estrazione, $O(\log n)$ inserimento |
| **Round-Robin (RR)** | Con prelazione | Coda circolare FIFO | Equità, ottimo tempo di risposta per processi interattivi | Overhead di context switch se $q$ è piccolo; degrada a FCFS se $q$ è grande | No | $O(1)$ |
| **Priority Scheduling** | Con o senza prelazione | Coda a priorità / Array di code | Supporta requisiti di importanza differenziata | Rischio di starvation per priorità basse; inversione delle priorità | Sì (risolta tramite aging) | $O(1)$ con code dedicate |
| **Code Multilivello** | Mista (priorità fissa o time-slice inter-coda) | Insieme di code fisse | Separazione funzionale dei processi (batch vs interattivi) | Rigidità: nessuna migrazione possibile; rischio starvation per le code inferiori | Sì (se inter-coda è a priorità fissa) | $O(1)$ per determinare la prima coda non vuota |
| **Code Multilivello con Retroazione** | Con prelazione dinamica | Multiple code con passaggio | Altamente flessibile; premia i processi I/O-bound e adatta dinamicamente le priorità | Algoritmo più complesso da configurare; elevato overhead di gestione | Evitata configurando opportunamente l'aging | $O(1)$ nella coda attiva, overhead di accounting dinamico |

---

## 5.4 Scheduling dei thread (Thread Scheduling)

Nei moderni sistemi operativi l'entità effettivamente schedulata dal kernel non è il processo nella sua interezza, bensì il singolo **thread**. La distinzione fondamentale tra thread a livello utente (gestiti da librerie nello spazio utente) e thread a livello kernel (gestiti direttamente dal sistema operativo) si riflette direttamente sulle modalità e sull'ambito di assegnazione della CPU.

---

### 5.4.1 Ambito della contesa (Contention Scope)

Nei modelli multithreading molti-a-uno e molti-a-molti, la libreria utente mappa i thread a livello utente sui thread del kernel disponibili (tramite le strutture intermedie denominate **processi leggeri** o **Lightweight Process, LWP**). Si definiscono due distinti ambiti di contesa:

1. **Ambito della contesa ristretto al processo** (Process-Contention Scope, PCS):
   * La competizione per ottenere la CPU avviene **esclusivamente tra i thread appartenenti al medesimo processo**.
   * La libreria dei thread pianifica l'esecuzione dei thread a livello utente associandoli a un LWP libero. Tale associazione non garantisce che il thread stia girando su una CPU fisica: ciò accade solo quando il sistema operativo schedula a sua volta il thread del kernel corrispondente.
   * La priorità è tipicamente stabilita dal programmatore.
2. **Ambito della contesa allargato al sistema** (System-Contention Scope, SCS):
   * La competizione per l'accesso alla CPU coinvolge **tutti i thread a livello kernel presenti nell'intero sistema**.
   * Il kernel decide quale thread inviare in esecuzione sulla CPU fisica.

Nei sistemi con modello uno-a-uno (come Linux e Windows), lo scheduling dei thread si basa **esclusivamente su SCS**, poiché ogni thread utente corrisponde direttamente a un'entità gestita dal kernel.

---

### 5.4.2 Scheduling di Pthread (Pthread Scheduling)

Lo standard POSIX (IEEE 1003.1c) definisce costanti e funzioni API per interrogare e impostare l'ambito della contesa al momento della creazione del thread:
* `PTHREAD_SCOPE_PROCESS`: pianifica i thread secondo lo schema PCS (modello molti-a-molti).
* `PTHREAD_SCOPE_SYSTEM`: pianifica i thread secondo lo schema SCS (assegna un LWP vincolato, vincolando il thread al kernel).

Sistemi operativi come Linux e macOS consentono **unicamente** `PTHREAD_SCOPE_SYSTEM`.

#### Codice d'esempio API Pthread
```c
#include <pthread.h>
#include <stdio.h>
#define NUM_THREADS 5

int main(int argc, char *argv[]) {
    int i, scope;
    pthread_t tid[NUM_THREADS];
    pthread_attr_t attr;

    /* Inizializza gli attributi con i valori di default */
    pthread_attr_init(&attr);

    /* Interroga l'ambito di contesa corrente */
    if (pthread_attr_getscope(&attr, &scope) != 0)
        fprintf(stderr, "Impossibile appurare l'ambito della contesa\n");
    else {
        if (scope == PTHREAD_SCOPE_PROCESS)
            printf("PTHREAD_SCOPE_PROCESS\n");
        else if (scope == PTHREAD_SCOPE_SYSTEM)
            printf("PTHREAD_SCOPE_SYSTEM\n");
        else
            fprintf(stderr, "Valore d'ambito della contesa non ammesso.\n");
    }

    /* Imposta l'ambito della contesa a SCS */
    pthread_attr_setscope(&attr, PTHREAD_SCOPE_SYSTEM);

    /* Generazione dei thread operativi */
    for (i = 0; i < NUM_THREADS; i++)
        pthread_create(&tid[i], &attr, runner, NULL);

    /* Attesa della terminazione di ciascun thread */
    for (i = 0; i < NUM_THREADS; i++)
        pthread_join(tid[i], NULL);
}

/* Funzione eseguita da ciascun thread */
void *runner(void *param) {
    /* Esecuzione del lavoro computazionale */
    pthread_exit(0);
}
```
*(Fonte slide 5b.6-5b.7 / Libro Fig. 5.10).*

---

## 5.5 Scheduling per sistemi a più processori (Multiple-Processor Scheduling)

La presenza di più processori fisici rende lo scheduling sensibilmente più complesso rispetto al caso monoprocessore. Il capitolo analizza l'evoluzione delle architetture moderne: **CPU multicore**, **core multithread**, **sistemi NUMA** e **multielaborazione eterogenea**.

---

### 5.5.1 Approcci allo scheduling per multiprocessori (Approaches to Multiple-Processor Scheduling)

Nelle architetture a **multiprocessori simmetrici** (Symmetric Multiprocessing, SMP), ogni CPU/core pianifica autonomamente il lavoro da svolgere. Esistono due strutture organizzative per le code dei processi pronti:

1. **Coda unica condivisa** (Common Ready Queue):
   * Tutti i thread risiedono in una coda comune a cui attingono tutti i core.
   * *Criticità:* Richiede stringenti meccanismi di sincronizzazione e lock per prevenire race condition (due processori che estraggono contemporaneamente lo stesso thread); il lock sulla coda unica diventa un collo di bottiglia scalando con molti core.
2. **Code private per core** (Per-Core Run Queues):
   * Ciascun core gestisce la propria coda privata di thread.
   * *Vantaggio:* Elimina la contesa sul lock centralizzato e favorisce la cache affinity.
   * *Svantaggio:* Richiede specifici algoritmi di bilanciamento del carico per evitare che alcuni core rimangano inattivi mentre altri sono sovraccarichi.

```
(a) Coda condivisa               (b) Code private per core
  +---+---+---+---+                 +---+   +---+   +---+
  |T0 |T1 |T2 |Tn |                 |T0 |   |T0 |   |T0 |
  +---+---+---+---+                 |T1 |   |T1 |   |T1 |
    /   |   |   \                   +---+   +---+   +---+
   v    v   v    v                    |       |       |
 [core0][core1]...[coreN]          [core0] [core1] [coreN]
```

---

### 5.5.2 Multiprocessori multicore (Multicore Processors)

La tendenza architetturale prevalente consiste nel posizionare più core su un singolo chip fisico, riducendo i consumi energetici e aumentando la velocità di interconnessione.
Quando un processore accede alla memoria centrale, si manifesta un **arresto per accesso alla memoria** (memory stall), causato dal disallineamento di velocità tra CPU e DRAM (cache miss). Durante il memory stall la CPU può rimanere inattiva per centinaia di cicli di clock.

Per ovviare a questo problema, i chip moderni adottano il **chip-multithreading** (CMT) o **hyper-threading** (nomenclatura Intel), integrando due o più **thread hardware** (logical processor) all'interno dello stesso core fisico.

```
Cicli computazionali (C) e Memory Stall (M) in un core multithread:

Thread 1: |  C  |    M    |  C  |    M    |  C  |
Thread 0:       |    M    |  C  |    M    |  C  |  C  |
Tempo:    -------------------------------------------->
```

#### I due livelli di scheduling nei sistemi multithreaded multicore
1. **Livello 1 (Software / Sistema Operativo):** Il kernel decide quale thread software assegnare a ciascun processore logico (hardware thread).
2. **Livello 2 (Hardware / Core fisico):** La circuiteria interna del core stabilisce, ciclo per ciclo, quale thread hardware commutare sull'unità esecutiva quando l'altro subisce un blocco per memoria o latenza.

---

### 5.5.3 Bilanciamento del carico (Load Balancing)

Nei sistemi SMP dotati di code private per core è indispensabile mantenere i carichi di lavoro equamente distribuiti tra tutte le CPU. Il **bilanciamento del carico** (load balancing) si attua attraverso due strategie complementari:

* **Push migration:** Un task periodico del kernel monitora il carico di ciascun processore e, se rileva squilibri significativi, "spinge" (push) i processi dalle code sovraccariche a quelle con carico minore.
* **Pull migration:** Quando un processore diventa inattivo (idle), preleva autonomamente ("pull") un task in attesa dalla coda di un processore occupato.

---

### 5.5.4 Predilezione per il processore (Processor Affinity)

Quando un thread è in esecuzione su una determinata CPU, la memoria cache locale di quel processore si popola dei dati e delle istruzioni del thread. Se il thread viene migrato su un altro core (a causa del bilanciamento del carico), il contenuto della cache originaria va perduto e la nuova cache deve essere ripopolata, comportando un elevato costo in termini di prestazioni. Questo fenomeno determina la **predilezione per il processore** (processor affinity):

* **Soft affinity:** Il sistema operativo tenta preferenzialmente di mantenere il thread sullo stesso processore, senza tuttavia fornirne una garanzia rigida (la migrazione è ammessa per preservare il bilanciamento del carico).
* **Hard affinity:** Il processo specifica vincolativamente, tramite chiamate di sistema (es. maschera di affinità CPU in Linux), l'insieme esatto di processori su cui è autorizzato a essere eseguito, impedendone la migrazione all'esterno di tale insieme.

---

### 5.5.5 Sistemi NUMA (NUMA and CPU Scheduling)

Nelle architetture ad **accesso non uniforme alla memoria** (Non-Uniform Memory Access, NUMA), la memoria fisica è distribuita tra diversi nodi collegati a specifiche CPU.
* **Funzionamento:** Una CPU accede alla memoria locale al proprio nodo molto più rapidamente di quanto non acceda alla memoria remota appartenente a un altro nodo CPU.
* **Politica di scheduling NUMA-aware:** Lo scheduler tenta di pianificare il thread sul core più vicino fisicamente al blocco di memoria in cui sono allocati i suoi dati.

*Conflitto intrinseco:* Esiste una contraddizione strutturale tra il **bilanciamento del carico** (che sposta i thread tra i core per saturare le CPU) e l'**affinità NUMA/cache** (che richiede la permanenza dei thread sullo stesso nodo).

---

### 5.5.6 Multielaborazione eterogenea (Heterogeneous Multiprocessing - HMP)

Nei moderni dispositivi mobili e nei chip ad alta efficienza (es. architettura ARM `big.LITTLE`) i core non sono identici:
* **Core ad alte prestazioni** (detti *big*): consumano più energia ma gestiscono carichi critici o thread interattivi con requisiti prestazionali elevati.
* **Core a risparmio energetico** (detti *LITTLE*): ottimizzati per il basso consumo, adatti a processi in background o a carichi di lavoro leggeri.

Lo scheduler deve classificare i processi in base alla loro intensità computazionale per indirizzarli sulla tipologia di core più consona, preservando l'autonomia della batteria.

---

## 5.6 Scheduling della CPU per sistemi real-time (Real-Time CPU Scheduling)

Nei sistemi **in tempo reale** (real-time) la correttezza del calcolo dipende non solo dal risultato logico, ma anche dall'**istante temporale** in cui esso viene prodotto.

* **Sistemi real-time soft** (Soft real-time): I compiti critici hanno la massima priorità, ma non vi è garanzia assoluta sul rispetto vincolante della scadenza temporale.
* **Sistemi real-time hard** (Hard real-time): Il task deve **tassativamente** completare l'elaborazione entro la propria scadenza temporale (**scadenza**, deadline); il mancato rispetto della deadline equivale al fallimento catastrofico dell'intero sistema.

---

### 5.6.1 Minimizzazione della latenza (Minimizing Latency)

L'intervallo temporale tra il verificarsi di un evento esterno e il momento in cui il processo preposto lo serve prende il nome di **latenza dell'evento** (event latency). Due componenti ne determinano l'ampiezza:

1. **Latenza di interruzione** (Interrupt Latency): Tempo necessario alla CPU per completare l'istruzione in corso, identificare l'interruzione, salvare il contesto di esecuzione e avviare la corretta routine di gestione dell'interruzione (Interrupt Service Routine, ISR).
2. **Latenza di dispatch** (Dispatch Latency): Intervallo necessario al dispatcher per fermare un processo e avviare il processo real-time.

```
Intervallo di risposta all'evento
|-------------------------------------------------------------------->|
|  Gestione dell'  |                  Latenza di dispatch            | Esecuzione
|   interruzione   |                                                 | Real-Time
+------------------+------------------------+------------------------+------------>
 Evento             Fase dei conflitti       Passaggio effettivo alla
                    (preemption e rilascio   modalità utente e cambio
                    risorse a bassa priorità) di contesto
```

La **fase dei conflitti** (conflict phase) della latenza di dispatch richiede:
1. La possibilità di attuare prelazione forzata su processi in esecuzione in modalità kernel.
2. Il rilascio tempestivo di risorse e sezioni critiche detenute da processi a priorità inferiore per cederle al processo a priorità elevata.

---

### 5.6.2 Scheduling basato su priorità (Priority-Based Scheduling)

I processi real-time operano tipicamente con compiti **periodici** (periodic tasks), che richiedono la CPU a intervalli regolari. Un processo periodico è formalmente caratterizzato da:
* **Tempo di elaborazione** $t$ (processing time): tempo di CPU richiesto per singola attivazione.
* **Periodo** $p$ (period): frequenza temporale con cui l'evento si ripete.
* **Scadenza** $d$ (deadline): intervallo entro cui il burst deve essere completato dal rilascio.
* **Vincolo strutturale:** $0 \le t \le d \le p$.
* **Tasso di frequenza** (rate) dell'attività periodica: pari a $\frac{1}{p}$.

Lo scheduler real-time deve essere **con prelazione e basato sulle priorità**, ma ciò garantisce unicamente vincoli di tipo *soft*. Per sistemi *hard* real-time occorrono politiche con garanzie deterministiche (admission control e deadline guarantee).

---

### 5.6.3 Scheduling a frequenza monotona (Rate-Monotonic Scheduling - RMS)

* **Scopo e principio:** Assegna priorità fisse ai task periodici applicando una funzione monotona rispetto alla frequenza: **a periodo più breve corrisponde priorità più elevata** (e viceversa: periodi più lunghi hanno priorità inferiore).
* **Modello:** Preemptive static-priority scheduling.
* **Ottimalità:** È dimostrato che RMS è ottimale tra gli algoritmi con assegnazione di priorità **statica**: se un insieme di processi non può essere schedulato con RMS rispettando le scadenze, non esiste alcun altro algoritmo a priorità statica in grado di farlo.

#### Limite teorico superiore di utilizzo (Worst-case CPU Utilization Bound)
Liu e Layland hanno dimostrato che per $N$ processi periodici, l'insieme rispetterà deterministicamente tutte le scadenze se l'utilizzo complessivo della CPU soddisfa la disuguaglianza:

$$U = \sum_{i=1}^{N} \frac{t_i}{p_i} \le N \left( 2^{1/N} - 1 \right)$$

*Significato rigoroso dei simboli:*
* $t_i$: tempo di calcolo/elaborazione del processo $P_i$.
* $p_i$: periodo del processo $P_i$.
* $U$: frazione totale di utilizzo della CPU.
* $N$: numero di processi periodici considerati.

*Valori notevoli del limite superiore:*
* Per $N=1$: $1(2^1 - 1) = 1{,}00$ (100%).
* Per $N=2$: $2(2^{1/2} - 1) = 2(\sqrt{2} - 1) \approx 2(0{,}414) \approx 0{,}828$ (**82,8%**).
* Per $N \rightarrow \infty$: $\lim_{N \rightarrow \infty} N(2^{1/N} - 1) = \ln 2 \approx 0{,}693$ (**69,3%**).

Se l'utilizzo è inferiore al bound, la schedulabilità è **garantita**. Se è compreso tra il bound e il 100%, il sistema potrebbe o meno violare le scadenze; se supera il 100%, il rispetto delle scadenze è impossibile su monoprocessore.

#### Esempio numerico 1: Schedulabile con successo
Dati due processi:
* $P_1$: Periodo $p_1 = 50$, Tempo di elaborazione $t_1 = 20$. Priorità alta (periodo più breve).
* $P_2$: Periodo $p_2 = 100$, Tempo di elaborazione $t_2 = 35$. Priorità bassa.

Utilizzo della CPU:
$$U = \frac{20}{50} + \frac{35}{100} = 0{,}40 + 0{,}35 = 0{,}75\ (75\%)$$
Poiché $75\% \le 82{,}8\%$, il test garantisce il rispetto delle scadenze.
Diagramma di Gantt:
```
+-------+--------------+-------+-------+--------------+-------+
|  P1   |      P2      |  P1   |  P2   |      P1      |  P2   |
+-------+--------------+-------+-------+--------------+-------+
0       20             50      70      85             120     150
(Deadlines: P1 a 50, 100, 150...; P2 a 100, 200...)
```
$P_1$ gira per 20 ms. A $t=20$, $P_2$ gira fino a $t=50$ (30 ms svolti, ne resta 5). A $t=50$, $P_1$ subisce il rilascio del nuovo periodo, prelaziona $P_2$ ed esegue fino a 70. A $t=70$, $P_2$ riprende e completa i suoi ultimi 5 ms a $t=75$, ampiamente prima della propria deadline (100).

#### Esempio numerico 2: Mancato rispetto della scadenza (Missed Deadline)
Si modifichino i parametri:
* $P_1$: Periodo $p_1 = 50$, Burst $t_1 = 25$.
* $P_2$: Periodo $p_2 = 80$, Burst $t_2 = 35$.

Utilizzo:
$$U = \frac{25}{50} + \frac{35}{80} = 0{,}50 + 0{,}4375 = 0{,}9375 \approx 94\%$$
$94\% > 82{,}8\%$ (il bound è superato).
*Dinamica temporale:*
1. $t=0 \rightarrow 25$: $P_1$ esegue e termina per il suo primo periodo.
2. $t=25 \rightarrow 50$: $P_2$ esegue per 25 ms (residuo 10 ms).
3. $t=50 \rightarrow 75$: Scatta il nuovo periodo di $P_1$ (priorità maggiore); $P_1$ prelaziona $P_2$ ed esegue fino a 75.
4. $t=75 \rightarrow 80$: $P_2$ riprende, ma a $t=80$ scade la deadline di $P_2$ avendo completato solo $25 + 5 = 30\text{ ms}$ sui 35 necessari.
**Risultato:** $P_2$ **manca la propria deadline** a $t=80$.

---

### 5.6.4 Scheduling con scadenza più imminente (Earliest-Deadline-First - EDF)

* **Scopo e principio:** Assegna le priorità in modo **dinamico** in base alla prossimità della scadenza: **più la scadenza è vicina nel tempo, più alta è la priorità**.
* **Vantaggio e ottimalità:** Non richiede che i processi siano strettamente periodici e teoricamente può raggiungere il **100% di utilizzo della CPU** senza mancare alcuna scadenza.

#### Esempio applicato al caso precedente (Burst 25/50 e 35/80)
Con $P_1 (50, 25)$ e $P_2 (80, 35)$, dove RMS falliva:
Diagramma di Gantt EDF:
```
+-------+--------------+-------+-------+--------------+-------+
|  P1   |      P2      |  P1   |  P2   |      P1      |  P2   |
+-------+--------------+-------+-------+--------------+-------+
0       25             50      75      85             110     145
```
* A $t=50$: $P_1$ ha scadenza a $t=100$. A $P_2$ restano 10 ms con scadenza a $t=80$.
* Poiché la scadenza di $P_2$ (80) è più imminente di quella di $P_1$ (100), $P_2$ **non subisce prelazione** e continua a girare fino a completarsi a $t=60$.
* Tutte le deadline vengono perfettamente rispettate.

---

### 5.6.5 Scheduling a ripartizione proporzionale (Proportional Share Scheduling)

* **Scopo e principio:** Alloca un numero totale $T$ di "quote" (shares) tra tutti i processi. Se a un'applicazione sono assegnate $N$ quote (con $N < T$), al processo è garantita una quota pari a $N/T$ del tempo totale di CPU.
* **Controllo di ammissione** (admission control): Se un nuovo processo richiede un numero di quote tale da eccedere il totale disponibile $T$, la richiesta viene respinta.

*Esempio delle slide/libro:*
Dato $T=100$ quote:
* $P_1 = 50$ quote (50% CPU).
* $P_2 = 15$ quote (15% CPU).
* $P_3 = 20$ quote (20% CPU).
Totale allocato = $85$ quote.
Se giunge $P_4$ richiedendo $30$ quote, l'admission control rifiuta l'ingresso poiché $85 + 30 = 115 > 100$.

---

### 5.6.6 Scheduling real-time di POSIX (POSIX Real-Time Scheduling API)

L'estensione POSIX.1b definisce funzioni e classi di scheduling per thread real-time:
1. `SCHED_FIFO`: I thread sono gestiti con coda FIFO senza prelazione temporale tra thread di pari priorità (non vi è time-slicing; il thread esegue finché non termina o si blocca).
2. `SCHED_RR`: Analogo a `SCHED_FIFO`, ma introduce il time-slicing (Round-Robin) tra thread aventi la medesima priorità.
3. `SCHED_OTHER`: Politica indefinita dallo standard, lasciata alle implementazioni specifiche dei singoli sistemi operativi.

---

## 5.7 Esempi di sistemi operativi (Operating System Examples)

---

### 5.7.1 Scheduling in Linux (Linux Scheduling)

L'evoluzione dello scheduler di Linux attraversa tre fasi principali:
1. *Prima del kernel 2.5:* Variante dello scheduler UNIX tradizionale.
2. *Kernel 2.5:* Introdotto lo **scheduler $O(1)$**:
   * Tempo costante di esecuzione indipendente dal numero di task.
   * Due array di priorità per CPU (**active** ed **expired**) allocati nella struttura `runqueue`.
   * Assegnazione di priorità real-time (0–99) e intervallo *nice* (100–139, corrispondente a -20...+19).
   * *Problema:* Tempi di risposta inadeguati e complessità euristica nella gestione dei processi interattivi.
3. *Dal kernel 2.6.23 in avanti:* Viene introdotto il **Completely Fair Scheduler (CFS)**.

#### Il Completely Fair Scheduler (CFS)
* **Principio:** Invece di assegnare quanti temporali fissi basati sulla priorità, il CFS opera ripartendo la percentuale di tempo CPU in proporzione al valore di *nice*.
* **Latenza prefissata** (target latency): Intervallo di tempo entro il quale tutti i task pronti devono poter essere eseguiti almeno una volta.
* **Tempo di esecuzione virtuale** (Virtual Run Time, `vruntime`): Variabile associata a ogni singolo task che traccia il tempo trascorso sulla CPU, scalato in base a un fattore di decadimento proporzionale alla priorità:
  * Priorità di default (*nice 0*): `vruntime` cresce esattamente pari al tempo fisico di esecuzione.
  * Priorità bassa (*nice > 0*, max +19): `vruntime` cresce **più velocemente** del tempo reale (il task viene penalizzato).
  * Priorità alta (*nice < 0*, min -20): `vruntime` cresce **più lentamente** del tempo reale (ottiene più CPU prima di essere superato).
* **Funzionamento e struttura dati:** Lo scheduler seleziona sempre il task con il **valore minore di `vruntime`**. I task pronti sono memorizzati in un **albero rosso-nero** (red-black tree), un albero binario di ricerca bilanciato la cui chiave d'ordine è `vruntime`:
  * Il nodo all'estrema sinistra (`rb_leftmost`) possiede la chiave minima e viene estratto in tempo $O(1)$ grazie al caching del puntatore.
  * L'inserimento di un task dopo l'esecuzione richiede $O(\log N)$ operazioni, dove $N$ è il numero di task presenti.

```
                 Albero Rosso-Nero CFS
                        [ T0 ]
                       /      \
                    [ T1 ]    [ T2 ]
                    /    \    /    \
                 [ T7 ]  ... ...  [ T9 ]
                   ^
                   |
             rb_leftmost (vruntime minimo -> Prossimo da eseguire)
    <--- Minore vruntime                        Maggiore vruntime --->
```

* **Domini di scheduling** (Scheduling Domains): Per i sistemi NUMA e multicore, Linux raggruppa i core in una gerarchia di domini basata sulla condivisione delle risorse (es. cache L2, cache L3, nodo NUMA) per limitare le migrazioni costose tra domini fisicamente distanti.

---

### 5.7.2 Scheduling in Windows (Windows Scheduling)

* **Principio:** Windows impiega uno scheduler basato su priorità con prelazione (**dispatcher**). Il thread con priorità numerica maggiore ha sempre accesso immediato alla CPU.
* **Struttura delle priorità:** 32 livelli complessivi (da 0 a 31):
  * **0:** Thread di gestione della memoria (Page Zero Initialization).
  * **1–15:** Priorità variabili (Variable Priorities) per thread interattivi, di sistema e utente.
  * **16–31:** Priorità in tempo reale (Real-Time Priorities), immuni a variazioni dinamiche di priorità.

* **Dinamica delle code e quanti:**
  * Ogni livello di priorità è gestito tramite una coda di thread pronti.
  * Al termine del quanto, il thread subisce prelazione. Se appartiene alla classe a priorità variabile, la sua priorità subisce un decremento graduale.
  * Quando un thread si sblocca da un'attesa I/O (es. tastiera, disco), la priorità riceve un **boost temporaneo** proporzionale alla lentezza della periferica (massimo incremento per l'I/O interattivo come tastiera e mouse), consentendo una risposta immediata all'utente.

---

### 5.7.3 Scheduling in Solaris (Solaris Scheduling)

Solaris impiega uno schema a **priorità con prelazione articolato in sei classi di scheduling**:
1. **Time Sharing (TS):** Classe di default a code con retroazione multilivello.
2. **Interactive (IA):** Per applicazioni grafiche e a finestre (priorità identica a TS).
3. **Real Time (RT):** Priorità deterministica massima per thread in tempo reale.
4. **System (SYS):** Riservata ai thread del kernel (es. deamon di paginazione).
5. **Fair Share (FSS):** Ripartizione basata su CPU share anziché priorità.
6. **Fixed Priority (FP):** Thread a priorità fissa senza variazioni temporali.

* **Conversione globale:** Lo scheduler converte le priorità interne delle singole classi in una **priorità globale unica** compresa tra **0 e 169**:
  * **0–59:** Classi TS, IA, FSS, FP.
  * **60–99:** Classe SYS.
  * **100–159:** Classe RT.
  * **160–169:** Thread di interrupt (massima priorità in assoluto nel sistema).

#### Tabella di Dispatch per Time-Sharing (Solaris Dispatch Table)
La classe Time-Sharing converte dinamicamente le priorità basandosi su una tabella caricabile in memoria configurata dal sysadmin:

| Priorità | Quanto di tempo (`time quantum`, ms) | Nuova priorità se quanto scaduto (`expired`) | Nuova priorità al ritorno dall'attesa (`sleep`) |
| :---: | :---: | :---: | :---: |
| **0** | 200 | 0 | 50 |
| **5** | 200 | 0 | 50 |
| **10** | 160 | 0 | 51 |
| **15** | 160 | 5 | 51 |
| **20** | 120 | 10 | 52 |
| **30** | 80 | 20 | 53 |
| **40** | 40 | 30 | 55 |
| **50** | 40 | 40 | 58 |
| **59** | 20 | 49 | 59 |

*(Trascrizione fedele della tabella di dispatch da slide 5b.42 / Libro Tabella 5.4).*

*Regola d'azione:* I thread che esauriscono l'intero quanto ricevono una priorità inferiore e un quanto maggiore al ciclo successivo; i thread che si addormentano per I/O (sleep) vengono premiati con una priorità significativamente superiore (es. da 0 passano a 50).

---

## 5.8 Valutazione degli algoritmi (Algorithm Evaluation)

Come selezionare l'algoritmo di scheduling più appropriato per uno specifico sistema operativo? Si definiscono preliminarmente le metriche target (es. massimizzare throughput con tempo di risposta $< 10\text{ ms}$) e si procede con metodologie quantitative:

1. **Modellazione deterministica** (Deterministic Modeling):
   * Tecnica di valutazione analitica che assume un carico di lavoro prefissato e predeterminato (traccia fissa di CPU burst) e calcola matematicamente le prestazioni di ciascun algoritmo su tale carico.
   * *Vantaggi:* Semplice, veloce ed esatta per il carico considerato.
   * *Limiti:* Troppo specifica: i risultati valgono rigorosamente solo per i dati numerici scelti.
2. **Modelli di reti di code** (Queueing Models):
   * Tratta il computer come una rete di server di elaborazione e code di attesa. Conoscendo i tassi di arrivo (distribuzione dei processi) e i tassi di servizio (distribuzione dei burst), si applica la teoria delle code.
   * **Formula di Little** (Little's Law):
     $$n = \lambda \times W$$
     *Significato:*
     * $n$: numero medio di processi presenti nella coda.
     * $\lambda$: tasso medio di arrivo di nuovi processi (es. processi al secondo).
     * $W$: tempo medio di attesa nella coda.
     * *Proprietà:* Vale per qualsiasi algoritmo di scheduling e qualsiasi distribuzione degli arrivi all'equilibrio stazionario.
3. **Simulazioni** (Simulations):
   * Programmazione di un modello software che simula i componenti del sistema operativo (orologio virtuale, code, CPU).
   * Per ottenere fedeltà, i dati di ingresso sono forniti tramite **nastri di traccia** (trace tapes), generati monitorando l'attività reale di un sistema operativo in produzione.
4. **Implementazione diretta** (Implementation):
   * Scrittura dell'algoritmo direttamente all'interno del kernel e sperimentazione sul campo con utenti e carichi reali. È l'approccio definitivo, ma presenta costi e rischi elevatissimi di instabilità.

---

## CHIUSURA DELLA DISPENSA DI STUDIO

### A) Concetti chiave (10-15 punti)
1. **CPU–I/O Burst Cycle:** L'esecuzione di ogni processo alterna fasi di calcolo computazionale e fasi di attesa di I/O; la frequenza dei burst computazionali decresce esponenzialmente con la loro durata.
2. **Preemption (Prelazione):** Capacità del sistema operativo di sottrarre forzatamente la CPU a un processo in esecuzione a favore di un altro processo.
3. **Dispatcher e Dispatch Latency:** Il componente che effettua concretamente il context switch, il passaggio a user mode e il riavvio del processo; la sua latenza è overhead puro.
4. **Effetto Convoglio:** Fenomeno per cui processi I/O-bound brevi rimangono bloccati dietro a lunghi processi CPU-bound (tipico di FCFS), abbattendo il throughput.
5. **Shortest-Job-First (SJF):** Algoritmo ottimale per la minimizzazione del tempo medio di attesa, approssimato nella realtà mediante media esponenziale dei burst passati.
6. **Round-Robin (RR):** Scheduling con prelazione basato su quanto temporale $q$; bilancia equità e reattività nei sistemi interattivi.
7. **Starvation e Aging:** L'attesa indefinita di processi a bassa priorità viene risolta aumentando progressivamente la loro priorità nel tempo.
8. **Code Multilivello con Retroazione (MFQ):** Struttura generale che adatta dinamicamente la priorità dei processi separandoli in base alla lunghezza dei loro burst.
9. **PCS vs SCS:** La contesa per la CPU può essere circoscritta all'interno dello stesso processo (PCS) o estesa all'intero sistema (SCS).
10. **Memory Stall e CMT/Hyper-Threading:** La latenza di accesso alla DRAM viene nascosta alternando thread hardware all'interno dello stesso core fisico.
11. **Processor Affinity e NUMA:** Conflitto fondamentale tra bilanciamento del carico e preservazione dei dati caldi nelle cache locali e nei nodi di memoria vicini.
12. **Schedulabilità Rate-Monotonic:** Assegna priorità inversamente al periodo; garantisce la schedulabilità se l'utilizzo non eccede $N(2^{1/N} - 1)$.
13. **Earliest-Deadline-First (EDF):** Priorità dinamica assegnata alla deadline più imminente; teoricamente in grado di saturare la CPU fino al 100%.
14. **Linux CFS e `vruntime`:** Ripartizione proporzionale della CPU tramite albero rosso-nero ordinato sul tempo di esecuzione virtuale pesato dal nice.

### B) Collegamenti (esplicitamente presenti nel testo)
* **Con il Capitolo 3 (Processi):** Concetto di processo, stati di transizione, PCB (Process Control Block), code di attesa e costo del context switch.
* **Con il Capitolo 4 (Thread):** Modelli multithreading (uno-a-uno, molti-a-molti), LWP (Lightweight Process), distinzione tra thread utente e kernel, standard POSIX Pthread.
* **Con il Capitolo 6 e 7 (Sincronizzazione):** La prelazione dello scheduler introduce corse critiche (race conditions) su dati condivisi nel kernel o nello spazio utente, richiedendo primitive di mutua esclusione e esponendo a fenomeni come l'inversione delle priorità.
* **Con il Capitolo 8 (Deadlock):** L'allocazione delle risorse da parte dello scheduler e il blocco delle chiamate di sistema possono innescare stalli se non attentamente orchestrati.
* **Con il Capitolo 9 e 10 (Memoria fisica e virtuale):** L'architettura NUMA correla direttamente lo scheduling dei core alla gestione dei frame fisici di memoria e all'impatto dei page fault.

### C) Possibili domande d'esame

#### Domande Teoriche
1. *Illustrare la differenza formale tra ambito della contesa ristretto al processo (PCS) e ambito della contesa allargato al sistema (SCS), spiegando per quale ragione i moderni sistemi operativi come Linux adottano esclusivamente SCS.*
2. *Dimostrare perché l'algoritmo Shortest-Job-First (SJF) è teoricamente ottimale nel minimizzare il tempo medio di attesa e illustrare come viene predetta la durata del burst successivo mediante media esponenziale.*
3. *Spiegare il conflitto ingegneristico che sussiste nei sistemi multiprocessore NUMA tra le politiche di bilanciamento del carico (load balancing) e i principi di predilezione per il processore (processor affinity).*
4. *Descrivere la struttura interna dello scheduler Linux CFS: variabili gestite (`vruntime`, nice), ruolo dell'albero rosso-nero e complessità computazionale delle operazioni di estrazione e reinserimento.*
5. *Confrontare gli algoritmi real-time Rate-Monotonic (RMS) ed Earliest-Deadline-First (EDF) evidenziandone la natura statica/dinamica delle priorità e i rispettivi limiti superiori di utilizzo della CPU.*

#### Esercizi Tipo da Esame
1. **Esercizio su SRTF vs RR:**
   Si considerino i seguenti processi:
   * $P_1$: Arrivo $t=0$, CPU burst = 8 ms
   * $P_2$: Arrivo $t=2$, CPU burst = 4 ms
   * $P_3$: Arrivo $t=3$, CPU burst = 2 ms
   * $P_4$: Arrivo $t=6$, CPU burst = 5 ms
   Tracciare il diagramma di Gantt e calcolare il tempo medio di attesa e di completamento (turnaround) per:
   a) Algoritmo Shortest Remaining Time First (SRTF).
   b) Algoritmo Round-Robin (RR) con quanto $q = 3\text{ ms}$.
2. **Esercizio su Schedulabilità Real-Time:**
   Un sistema real-time periodico è composto da tre processi:
   * $T_1$: periodo $p_1 = 20$, calcolo $t_1 = 5$
   * $T_2$: periodo $p_2 = 50$, calcolo $t_2 = 10$
   * $T_3$: periodo $p_3 = 25$, calcolo $t_3 = 7$
   a) Assegnare le priorità secondo l'algoritmo Rate-Monotonic (RMS).
   b) Verificare se il set di processi soddisfa la condizione sufficiente di Liu-Layland.
   c) Se la condizione di Liu-Layland non è verificata, determinare se i task sono schedulabili tramite Earliest-Deadline-First (EDF) e motivare la risposta.
3. **Esercizio sulla Legge di Little:**
   In un server con scheduler FCFS arrivano mediamente 40 richieste al secondo. Se il numero medio di processi presenti nella ready queue è misurato pari a 6:
   a) Calcolare il tempo medio di attesa in coda $W$.
   b) Se a seguito di un aggiornamento del carico il tempo medio di attesa raddoppia e la frequenza di arrivo passa a 50 richieste/s, determinare il nuovo numero medio di processi in attesa.