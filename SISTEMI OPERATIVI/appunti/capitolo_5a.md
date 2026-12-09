# CAPITOLO 5: Scheduling della CPU, dei Processi e dei Thread

---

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
1. **Da esecuzione ad attesa** (running \\(\rightarrow\\) waiting): il processo richiede un'operazione di I/O bloccante o invoca una chiamata di sincronizzazione come `wait()`.
2. **Da esecuzione a pronto** (running \\(\rightarrow\\) ready): si verifica un'interruzione esterna (ad esempio l'interruzione periodica del timer di sistema).
3. **Da attesa a pronto** (waiting \\(\rightarrow\\) ready): si verifica il completamento di un'operazione di I/O o l'occorrenza di un segnale atteso.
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

---

### 5.3.1 Scheduling in ordine d'arrivo (First-Come, First-Served - FCFS)

* **Scopo e principio:** È l'algoritmo concettualmente più elementare: alloca la CPU al processo che la richiede per primo.
* **Funzionamento:** La politica è rigidamente **senza prelazione** (nonpreemptive). Quando un processo richiede l'uso della CPU, il suo PCB viene accodato; non appena il processore torna libero, viene assegnato al processo in testa, il quale lo trattiene fino al completamento del suo CPU burst o a una richiesta di I/O.
* **Strutture dati:** Viene implementato mediante una classica **coda FIFO** (First-In, First-Out). L'inserimento del PCB avviene in coda (tail) con complessità \\(O(1)\\), l'estrazione avviene dalla testa (head) con complessità \\(O(1)\\).
* **Vantaggi:** Estrema semplicità implementativa e determinismo.
* **Svantaggi e anomalie:** Il tempo medio di attesa varia fortemente in base all'ordine di arrivo dei processi ed è generalmente elevato. Soffre in modo critico dell'**effetto convoglio** (convoy effect): se un processo con prevalenza di calcolo (CPU-bound) occupa la CPU per un lungo periodo, tutti i processi con prevalenza di I/O (I/O-bound) con burst brevissimi rimangono bloccati in coda, lasciando i dispositivi di I/O completamente inattivi e riducendo il throughput globale del sistema.

#### Esempio numerico ed effetto convoglio
Si considerino tre processi \\(P_1, P_2, P_3\\) che si presentano al tempo \\(t=0\\) con le seguenti durate di burst:

| Processo | Durata del CPU Burst (ms) |
| :---: | :---: |
| \\(P_1\\) | 24 |
| \\(P_2\\) | 3 |
| \\(P_3\\) | 3 |

##### Caso A: Ordine di arrivo \\(P_1, P_2, P_3\\)
Diagramma di Gantt:
```
+------------------------------------+-------+-------+
|                 P1                 |  P2   |  P3   |
+------------------------------------+-------+-------+
0                                   24      27      30
```
* Tempi di attesa: \\(P_1 = 0\text{ ms}\\), \\(P_2 = 24\text{ ms}\\), \\(P_3 = 27\text{ ms}\\).
* **Tempo medio di attesa:** \\(\frac{0 + 24 + 27}{3} = \frac{51}{3} = 17\text{ ms}\\).

##### Caso B: Ordine di arrivo \\(P_2, P_3, P_1\\) (processi brevi anticipati)
Diagramma di Gantt:
```
+-------+-------+------------------------------------+
|  P2   |  P3   |                 P1                 |
+-------+-------+------------------------------------+
0       3       6                                   30
```
* Tempi di attesa: \\(P_2 = 0\text{ ms}\\), \\(P_3 = 3\text{ ms}\\), \\(P_1 = 6\text{ ms}\\).
* **Tempo medio di attesa:** \\(\frac{0 + 3 + 6}{3} = \frac{9}{3} = 3\text{ ms}\\).

Il semplice riordino riduce il tempo medio di attesa da \\(17\text{ ms}\\) a \\(3\text{ ms}\\), dimostrando l'impatto deleterio dell'effetto convoglio.

---

### 5.3.2 Scheduling per brevità (Shortest-Job-First - SJF)

* **Scopo e principio:** Assegna la CPU al processo che possiede il CPU burst successivo di lunghezza minima. A parità di burst, si ricorre al criterio FCFS per rompere la parità. Formalmente, il termine più accurato è *shortest-next-CPU-burst*, poiché l'algoritmo valuta la singola sequenza successiva e non la durata vitale complessiva del processo.
* **Ottimalità teorica:** È dimostrato che l'algoritmo SJF è **ottimale** nel minimizzare il tempo medio di attesa per un dato insieme statico di processi. Anticipare un processo breve rispetto a uno lungo riduce l'attesa del processo breve di una quantità superiore rispetto all'aumento subito dal processo lungo.
* **Strutture dati:** Coda con priorità ordinata in base alla durata del CPU burst (gestibile con heap binario con inserimento \\(O(\log n)\\) ed estrazione \\(O(1)\\)).

#### Esempio numerico (SJF senza prelazione)
Si consideri il seguente insieme di processi con arrivo al tempo \\(t=0\\):

| Processo | Durata del Burst (ms) |
| :---: | :---: |
| \\(P_1\\) | 6 |
| \\(P_2\\) | 8 |
| \\(P_3\\) | 7 |
| \\(P_4\\) | 3 |

Ordinamento in base al burst minimo: \\(P_4 (3) \rightarrow P_1 (6) \rightarrow P_3 (7) \rightarrow P_2 (8)\\).
Diagramma di Gantt:
```
+-------+--------------+------------------+--------------------+
|  P4   |      P1      |        P3        |         P2         |
+-------+--------------+------------------+--------------------+
0       3              9                 16                   24
```
* Tempi di attesa: \\(P_4 = 0\text{ ms}\\), \\(P_1 = 3\text{ ms}\\), \\(P_3 = 9\text{ ms}\\), \\(P_2 = 16\text{ ms}\\).
* **Tempo medio di attesa:** \\(\frac{0 + 3 + 9 + 16}{4} = \frac{28}{4} = 7\text{ ms}\\) (rispetto ai \\(10{,}25\text{ ms}\\) che si otterrebbero con FCFS nell'ordine \\(P_1, P_2, P_3, P_4\\)).

#### Predizione dei burst futuri mediante media esponenziale
Sui sistemi reali a breve termine è impossibile conoscere deterministicamente a priori la durata del prossimo CPU burst. SJF viene pertanto approssimato predicendone il valore sulla base del comportamento storico recente tramite la tecnica della **media esponenziale** (exponential average):

\\[\tau_{n+1} = \alpha t_n + (1 - \alpha)\tau_n\\]

*Significato rigoroso dei simboli:*
* \\(t_n\\): durata effettiva dell'\\(n\\)-esimo CPU burst appena concluso (rappresenta l'informazione storica più recente).
* \\(\tau_{n+1}\\): valore predetto per il successivo \\((n+1)\\)-esimo CPU burst.
* \\(\tau_n\\): valore predetto per l'\\(n\\)-esimo CPU burst (sintesi della storia passata).
* \\(\alpha\\): fattore di smorzamento/peso relativo, con vincolo \\(0 \le \alpha \le 1\\).

Sviluppo matematico per sostituzioni successive:
\\[\tau_{n+1} = \alpha t_n + (1-\alpha)\alpha t_{n-1} + \dots + (1-\alpha)^j \alpha t_{n-j} + \dots + (1-\alpha)^{n+1}\tau_0\\]

Poiché \\(\alpha \le 1\\) e \\((1-\alpha) < 1\\), il peso \\((1-\alpha)^j \alpha\\) decresce esponenzialmente per i burst più remoti nel tempo.
* **Casi limite del parametro \\(\alpha\\):**
  * Se \\(\alpha = 0\\): \\(\tau_{n+1} = \tau_n\\). La storia recente viene ignorata, la stima rimane costante.
  * Se \\(\alpha = 1\\): \\(\tau_{n+1} = t_n\\). Conta esclusivamente l'ultimo burst misurato; la storia passata è considerata irrilevante.
  * Valore tipico: \\(\alpha = 1/2 = 0{,}5\\), che bilancia equamente storia recente e passato consolidato.

#### Versione con prelazione: Shortest-Remaining-Time-First (SRTF)
Quando un nuovo processo giunge nella ready queue mentre un altro è in esecuzione, il suo burst residuo potrebbe essere inferiore al tempo restante del processo attivo.
* **SJF con prelazione (SRTF):** Sottrae forzatamente la CPU al processo corrente per assegnarla al nuovo arrivato.
* **SJF senza prelazione:** Consente al processo in corso di terminare il proprio burst prima di rivalutare la coda.

##### Esempio comparativo SRTF
Si considerino i seguenti processi con tempi di arrivo disgiunti:
* \\(P_1\\): Arrivo = \\(0\text{ ms}\\), Burst = \\(8\text{ ms}\\)
* \\(P_2\\): Arrivo = \\(1\text{ ms}\\), Burst = \\(4\text{ ms}\\)
* \\(P_3\\): Arrivo = \\(2\text{ ms}\\), Burst = \\(9\text{ ms}\\)
* \\(P_4\\): Arrivo = \\(3\text{ ms}\\), Burst = \\(5\text{ ms}\\)

Diagramma di Gantt SRTF:
```
+---+-------+-------+--------------+------------------+
|P1 |  P2   |  P4   |      P1      |        P3        |
+---+-------+-------+--------------+------------------+
0   1       5      10             17                 26
```
1. A \\(t=0\\): parte \\(P_1\\) (unico presente).
2. A \\(t=1\\): arriva \\(P_2\\) con burst 4. A \\(P_1\\) restano \\(8-1=7\text{ ms}\\). Poiché \\(4 < 7\\), avviene prelazione. \\(P_2\\) ottiene la CPU.
3. A \\(t=2\\): arriva \\(P_3\\) (burst 9). A \\(P_2\\) restano 3 ms (\\(3 < 9\\)), \\(P_2\\) continua.
4. A \\(t=3\\): arriva \\(P_4\\) (burst 5). A \\(P_2\\) restano 2 ms (\\(2 < 5\\)), \\(P_2\\) continua.
5. A \\(t=5\\): \\(P_2\\) termina. Pronti: \\(P_4 (5)\\), \\(P_1 (7)\\), \\(P_3 (9)\\). Minimo è \\(P_4\\), che gira da 5 a 10.
6. A \\(t=10\\): \\(P_4\\) termina. Pronti: \\(P_1 (7)\\), \\(P_3 (9)\\). Gira \\(P_1\\) da 10 a 17.
7. A \\(t=17\\): \\(P_1\\) termina. Gira \\(P_3\\) da 17 a 26.

Calcolo dei tempi di attesa:
* \\(P_1\\): attende da 1 a 10 \\(\rightarrow 10 - 1 = 9\text{ ms}\\).
* \\(P_2\\): attende da 1 a 1 \\(\rightarrow 1 - 1 = 0\text{ ms}\\).
* \\(P_4\\): arriva a 3, eseguito a 5 \\(\rightarrow 5 - 3 = 2\text{ ms}\\).
* \\(P_3\\): arriva a 2, eseguito a 17 \\(\rightarrow 17 - 2 = 15\text{ ms}\\).
* **Tempo medio di attesa:** \\(\frac{9 + 0 + 2 + 15}{4} = \frac{26}{4} = 6{,}5\text{ ms}\\).

*Svantaggio critico di SJF/SRTF:* **Starvation** (attesa indefinita) dei processi con burst lunghi in caso di flusso continuo di processi brevi.

---

### 5.3.3 Scheduling circolare (Round-Robin - RR)

* **Scopo e principio:** Concepito appositamente per i sistemi interattivi e time-sharing, garantisce un'equa ripartizione della CPU e un eccellente tempo di risposta.
* **Funzionamento:** È un algoritmo **con prelazione** analogo a FCFS, ma dotato di preemption temporale. A ogni processo viene assegnata una porzione fissa di tempo di CPU denominata **quanto di tempo** o **frazione di tempo** (time quantum / time slice), generalmente compresa tra \\(10\\) e \\(100\text{ millisecondi}\\). Lo scheduler scorre la coda: se il processo termina o si blocca prima della scadenza del quanto, rilascia la CPU; se allo scadere del quanto il processo è ancora in esecuzione, il timer hardware genera un'interruzione, il sistema compie un context switch e il processo uscente viene reinserito in coda.
* **Strutture dati:** **Coda circolare FIFO** di PCB. I nuovi processi o quelli prelazionati vengono accodati in fondo; le estrazioni avvengono in testa.
* **Garanzie temporali formali:**
  Dati \\(n\\) processi nella ready queue e un quanto \\(q\\):
  * Ciascun processo riceve \\(1/n\\) del tempo totale di CPU in porzioni massime di \\(q\\).
  * **Tempo massimo di attesa prima del quanto successivo:** Nessun processo attende più di:
    \\[(n - 1) \times q\\]

#### Esempio numerico Round-Robin
Processi: \\(P_1\\) (24 ms), \\(P_2\\) (3 ms), \\(P_3\\) (3 ms) arrivati a \\(t=0\\), con quanto \\(q = 4\text{ ms}\\):

Diagramma di Gantt:
```
+-------+-------+-------+-------+-------+-------+-------+-------+
|  P1   |  P2   |  P3   |  P1   |  P1   |  P1   |  P1   |  P1   |
+-------+-------+-------+-------+-------+-------+-------+-------+
0       4       7      10      14      18      22      26      30
```
* \\(P_1\\) riceve i primi 4 ms (residuo 20);
* \\(P_2\\) viene eseguito per 3 ms (termina a \\(t=7\\));
* \\(P_3\\) viene eseguito per 3 ms (termina a \\(t=10\\));
* \\(P_1\\) esegue i restanti 20 ms in blocchi da 4 ms fino a \\(t=30\\).

*Tempi di attesa:*
* \\(P_1\\): attende l'intervallo \\( \rightarrow 10 - 4 = 6\text{ ms}\\).
* \\(P_2\\): attende l'intervallo \\( \rightarrow 4\text{ ms}\\).
* \\(P_3\\): attende l'intervallo \\( \rightarrow 7\text{ ms}\\).
* **Tempo medio di attesa:** \\(\frac{6 + 4 + 7}{3} = \frac{17}{3} \approx 5{,}66\text{ ms}\\).

#### Relazione tra dimensione del quanto e cambio di contesto
Le prestazioni di RR dipendono criticamente dalla scelta del quanto \\(q\\):
* **Se \\(q \rightarrow \infty\\):** RR degenera esattamente in **FCFS**.
* **Se \\(q\\) è eccessivamente piccolo:** L'overhead dovuto ai continui context switch (tipicamente \\(< 10\ \mu\text{s}\\)) degrada l'efficienza complessiva.

*Esempio del testo su processo singolo con burst = 10 ms:*
1. Con \\(q = 12\\): 0 context switch (termina entro il quanto).
2. Con \\(q = 6\\): 1 context switch (subisce 1 prelazione a \\(t=6\\)).
3. Con \\(q = 1\\): 9 context switch (enorme dispersione di cicli).

```
Process time = 10 ms
Quantum = 12  |------------------------------| (0 switch)
Quantum = 6   |---------------|--------------| (1 switch)
Quantum = 1   |-|-|-|-|-|-|-|-|-|-|            (9 switch)
```

* **Regola empirica:** Circa l'**80% dei CPU burst** deve risultare più breve della dimensione del quanto \\(q\\).

---

### 5.3.4 Scheduling con priorità (Priority Scheduling)

* **Scopo e principio:** Associa a ciascun processo un valore numerico di priorità; la CPU viene allocata al processo dotato della **priorità più elevata**.
* **Convenzione numerica:** Nei sistemi operativi tradizionali (e nelle trattazioni teoriche del testo) si adotta convenzionalmente la regola per cui a **valore numerico intero minore corrisponde priorità maggiore** (es. in UNIX/Linux range nice da -20 a 19; su Windows e Solaris, come vedremo, le scale sono invece crescenti).
* **Varianti:**
  * **Con prelazione:** Se un processo giunge con priorità strettamente maggiore di quello in esecuzione, il processo corrente viene interrotto e retrocesso nella ready queue.
  * **Senza prelazione:** Il nuovo processo ad alta priorità viene collocato semplicemente in testa alla coda pronti, attendendo il rilascio spontaneo.
* **Relazione con SJF:** L'algoritmo SJF è un caso particolare di Priority Scheduling, dove la priorità associata \\(p\\) è pari all'inverso del prossimo CPU burst predetto (\\(p = 1/\tau_{n+1}\\)).

#### Esempio numerico (Priority Scheduling senza prelazione)
Processi arrivati a \\(t=0\\) (priorità: intero più basso = priorità più alta):

| Processo | Burst (ms) | Priorità |
| :---: | :---: | :---: |
| \\(P_1\\) | 10 | 3 |
| \\(P_2\\) | 1 | 1 |
| \\(P_3\\) | 2 | 4 |
| \\(P_4\\) | 1 | 5 |
| \\(P_5\\) | 5 | 2 |

Ordine di esecuzione: \\(P_2 (\text{prio } 1) \rightarrow P_5 (\text{prio } 2) \rightarrow P_1 (\text{prio } 3) \rightarrow P_3 (\text{prio } 4) \rightarrow P_4 (\text{prio } 5)\\).
Diagramma di Gantt:
```
+---+---------------+--------------------+-------+---+
|P2 |      P5       |         P1         |  P3   |P4 |
+---+---------------+--------------------+-------+---+
0   1               6                   16      18  19
```
* Tempi di attesa: \\(P_2=0\\), \\(P_5=1\\), \\(P_1=6\\), \\(P_3=16\\), \\(P_4=18\\).
* **Tempo medio di attesa:** \\(\frac{0 + 1 + 6 + 16 + 18}{5} = \frac{41}{5} = 8{,}2\text{ ms}\\).

#### Anomalie e soluzioni: Starvation e Aging
* **Problema dell'attesa indefinita o fame** (starvation / indefinite blocking): Un flusso continuo di processi ad alta priorità può impedire indefinitamente l'accesso alla CPU da parte di processi a bassa priorità. Il testo riporta il celebre aneddoto dell'IBM 7094 del MIT, dove al momento dello spegnimento nel 1973 fu trovato un processo sottomesso nel 1967 che non era mai stato mandato in esecuzione.
* **Soluzione - Invecchiamento** (aging): Incremento graduale e progressivo della priorità dei processi che stazionano nella ready queue da lungo tempo. Ad esempio, se le priorità variano da 127 (minima) a 0 (massima), incrementando la priorità di 1 unità al secondo, un processo con priorità 127 raggiungerà la priorità 0 in circa due minuti.

---

### 5.3.5 Scheduling a code multilivello (Multilevel Queue Scheduling)

* **Scopo e problema:** Con un'unica ready queue, individuare il processo a priorità più alta richiede ricerche \\(O(n)\\) oppure complesse strutture dati ad albero. Inoltre, i processi presentano requisiti eterogenei che richiedono tempi di risposta differenti.
* **Funzionamento:** La ready queue viene partizionata fisicamente in più code distinte, ciascuna associata a una specifica classe di processi o a un intervallo di priorità:
  1. Processi in tempo reale (massima priorità).
  2. Processi di sistema.
  3. Processi interattivi (foreground).
  4. Processi batch (background, priorità minima).
* **Algoritmi intra-coda e inter-coda:**
  * **Intra-coda:** Ogni singola coda può adottare un proprio algoritmo indipendente (es. Round-Robin per i processi interattivi per favorire la reattività; FCFS per i processi batch).
  * **Inter-coda:** La selezione tra le code è tipicamente a **priorità fissa con prelazione** (nessun processo nella coda \\(i\\) può essere eseguito se vi sono processi nelle code da \\(0\\) a \\(i-1\\)) oppure a **ripartizione della porzione di tempo** (time-slice) tra le code (es. Coda foreground riceve l'80% del tempo CPU in RR, Coda background riceve il 20% in FCFS).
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
* **Coda 0:** Round-Robin con quanto \\(q = 8\text{ ms}\\).
* **Coda 1:** Round-Robin con quanto \\(q = 16\text{ ms}\\).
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
| **FCFS** | Senza prelazione | Coda FIFO | Semplicità, basso overhead | Tempo medio di attesa elevato; effetto convoglio | No | \\(O(1)\\) |
| **SJF / SRTF** | Senza prelazione (SJF) / Con prelazione (SRTF) | Heap / Coda a priorità | Minimizza il tempo medio di attesa (ottimale) | Impossibile conoscere i burst futuri (richiede predizione esponenziale) | Sì (per processi lunghi) | \\(O(1)\\) estrazione, \\(O(\log n)\\) inserimento |
| **Round-Robin (RR)** | Con prelazione | Coda circolare FIFO | Equità, ottimo tempo di risposta per processi interattivi | Overhead di context switch se \\(q\\) è piccolo; degrada a FCFS se \\(q\\) è grande | No | \\(O(1)\\) |
| **Priority Scheduling** | Con o senza prelazione | Coda a priorità / Array di code | Supporta requisiti di importanza differenziata | Rischio di starvation per priorità basse; inversione delle priorità | Sì (risolta tramite aging) | \\(O(1)\\) con code dedicate |
| **Code Multilivello** | Mista (priorità fissa o time-slice inter-coda) | Insieme di code fisse | Separazione funzionale dei processi (batch vs interattivi) | Rigidità: nessuna migrazione possibile; rischio starvation per le code inferiori | Sì (se inter-coda è a priorità fissa) | \\(O(1)\\) per determinare la prima coda non vuota |
| **Code Multilivello con Retroazione** | Con prelazione dinamica | Multiple code con passaggio | Altamente flessibile; premia i processi I/O-bound e adatta dinamicamente le priorità | Algoritmo più complesso da configurare; elevato overhead di gestione | Evitata configurando opportunamente l'aging | \\(O(1)\\) nella coda attiva, overhead di accounting dinamico |

---
