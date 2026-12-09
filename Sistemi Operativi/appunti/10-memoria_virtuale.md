Ecco il riassunto tecnico e completo del **Capitolo 10: Memoria Virtuale** (*Virtual Memory*), redatto secondo la struttura e i contenuti esatti definiti nel testo di riferimento e nelle diapositive ufficiali del corso.

---

# CAPITOLO 10: MEMORIA VIRTUALE (*Virtual Memory*)

---

## 10.1 Concetti di Base (*Background*)

### Definizione Formale e Scopo
La **memoria virtuale** (*virtual memory*) è una tecnica di gestione della memoria che separa lo spazio di indirizzamento logico dell'utente dalla memoria fisica reale dell'elaboratore. Tale meccanismo consente di eseguire processi la cui dimensione complessiva supera la quantità di memoria fisica (RAM) disponibile nel sistema.

### Separazione tra Memoria Logica e Memoria Fisica
Nelle architetture che non adottano la memoria virtuale, l'intero programma deve risiedere in memoria fisica prima di poter essere eseguito. Con la memoria virtuale, lo **spazio di indirizzamento logico** (*logical address space*) rappresenta la vista logica e contigua di come il programma è memorizzato. L'hardware, guidato dall'unità di gestione della memoria (MMU) e dal sistema operativo, mappa tali indirizzi logici in indirizzi fisici non contigui situati nei **frame** (*frames*) della RAM o nello **spazio di swap** (*swap space*) su disco.

### Spazio di Indirizzamento Sparso (*Sparse Address Space*)
La memoria virtuale permette la creazione di uno **spazio di indirizzamento sparso** (*sparse address space*), ovvero uno spazio logico che contiene ampie aree non allocate (buchi) tra lo **stack** e l'**heap**. Tali buchi occupano spazio logico senza richiedere l'allocazione immediata di frame di memoria fisica reale, venendo allocati unicamente quando lo stack o l'heap si espandono dinamicamente.

### Vantaggi Sistemici
1. **Aumento del grado di multiprogrammazione** (*degree of multiprogramming*): poiché ogni processo occupa meno memoria fisica, è possibile mantenere simultaneamente in RAM un numero maggiore di processi.
2. **Efficienza dell'I/O**: la quantità di I/O necessaria per caricare o scambiare un processo si riduce, poiché vengono trasferite unicamente le pagine effettivamente lette o eseguite.
3. **Semplificazione della condivisione**: file e memoria possono essere condivisi in modo trasparente tra processi mediante il tracciamento di pagine comuni.

---

## 10.2 Paginazione su Richiesta (*Demand Paging*)

### Meccanismo Fondamentale e Componenti
La **paginazione su richiesta** (*demand paging*) è l'architettura primaria per l'implementazione della memoria virtuale. Le pagine di un programma vengono caricate nella memoria principale unicamente quando vengono lette o eseguite dall'Istruzione Corrente.
- **Paginatore** (*pager*): componente del sistema operativo (spesso identificato formalmente come il gestore dello *swapping* pigro o *lazy swapper*) che gestisce lo scambio delle singole pagine tra memoria fisica e disco, a differenza di uno *swapper* tradizionale che manipola interi processi.

```
                +-----------------------+
                |  Accesso a Istruzione |
                +-----------+-----------+
                            |
                            v
                +-----------------------+
                | Controllo Tabella     |
                | delle Pagine          |
                +-----------+-----------+
                            |
              +-------------+-------------+
              |                           |
      [Bit v = Valid]             [Bit v = Invalid]
              |                           |
              v                           v
     +-----------------+        +--------------------+
     | Accesso Diretto |        | Ttrap / Eccezione: |
     |  Memoria RAM    |        |  PAGE FAULT        |
     +-----------------+        +---------+----------+
                                          |
                                          v
                                +--------------------+
                                | Caricamento da     |
                                | Memoria Secondaria |
                                +--------------------+
```

### Struttura Dati: Bit di Validità/Invalidità (*Valid-Invalid Bit*)
Ogni voce della **tabella delle pagine** (*page table*) include un bit speciale denominato **bit di validità/invalidità** (*valid-invalid bit*):
- **Valore \\(v\\) (valid)**: indica che la pagina associata è presente nella memoria fisica e appartiene allo spazio di indirizzamento logico legale del processo.
- **Valore \\(i\\) (invalid)**: indica che la pagina non è valida (fuori dallo spazio logico del processo) oppure è valida ma si trova attualmente memorizzata su disco (*swap space*).

### Gestione del Page Fault passo per passo
Un'eccezione di **mancanza di pagina** (**page fault**) si verifica quando la CPU tenta di accedere a una pagina il cui bit nella tabella delle pagine è impostato a \\(i\\). La procedura di gestione eseguita dal **gestore del page fault** (*page fault handler*) si articola nei seguenti passi esatti:

1. **Trap al sistema operativo**: l'hardware genera un'interruzione interna (trap) notifica che l'indirizzo参照ato non è presente in RAM.
2. **Verifica della legittimità**: il sistema operativo consulta la tabella interna del processo (contenuta nel PCB) per verificare se il riferimento all'indirizzo era valido e legale.
   - Se l'accesso non è valido, il processo viene terminato con un errore di segmentazione (*segmentation fault*).
   - Se l'accesso è valido, si procede con il recupero della pagina dal disco.
3. **Ricerca di un frame libero**: il sistema operativo cerca un **frame libero** (*free frame*) nella lista dei frame disponibili.
4. **I/O di lettura da disco**: viene schedulata un'operazione di lettura del disco per caricare la pagina richiesta all'interno del frame libero individuato.
5. **Aggiornamento delle strutture dati**: completato il trasferimento di I/O, il sistema operativo aggiorna la tabella delle pagine del processo impostando il bit di validità a \\(v\\) e inserendo il numero di frame corrispondente.
6. **Ripristino del contesto e riavvio dell'istruzione**: il sistema operativo ripristina lo stato della CPU e riavvia l'istruzione che aveva causato l'interruzione (*instruction restart*), la quale ora potrà accedere al dato residente in memoria.

### Paginazione su Richiesta Pura (*Pure Demand Paging*) e Azzeramento
- **Paginazione su richiesta pura** (*pure demand paging*): configurazione estrema in cui un processo viene avviato con zero pagine caricate in memoria RAM (\\(v = 0\\) per tutte le pagine). L'esecuzione della prima istruzione causa un page fault immediato, così come le successive fino a stabilizzare il set di pagine di lavoro.
- **Azzeramento su richiesta** (**Zero-Fill-on-Demand**): tecnica di sicurezza hardware e software secondo cui i frame liberi allocati a un processo vengono azzerati (riempiti con valori zero) esattamente nel momento dell'allocazione, cancellando dati residui scritti da processi precedenti.

### Supporto Hardware e Riavvio dell'Istruzione (*Instruction Restart*)
La paginazione su richiesta richiede un hardware in grado di effettuare il **riavvio dell'istruzione** (*instruction restart*) in qualsiasi fase di esecuzione. Se il page fault si verifica durante il recupero di un operando (ad esempio in un'istruzione di copia blocco tra registri o memoria come `MVC` su architetture IBM), la CPU deve salvare lo stato precedente e ripristinare i registri allo stato esatto in cui si trovavano prima dell'inizio dell'istruzione.

---

### Prestazioni della Paginazione su Richiesta e Tempo di Accesso Effettivo (EAT)

#### Formula del Tempo di Accesso Effettivo (EAT)
Il **tempo di accesso effettivo** (**Effective Access Time**, EAT) misura la latenza media di accesso alla memoria considerando la probabilità che si verifichi un page fault.

\\[\text{EAT} = (1 - p) \cdot ma + p \cdot \text{tempo\_servizio\_page\_fault}\\]

**Simboli:**
- \\(p\\): **tasso di page fault** (*page-fault rate*), con \\(0 \le p \le 1\\). Rappresenta la probabilità che un generico accesso alla memoria generi un page fault.
- \\(ma\\): **tempo di accesso alla memoria fisica** (*memory access time*), espresso tipicamente in nanosecondi (\\(\text{ns}\\)).
- \\(\text{tempo\_servizio\_page\_fault}\\): latenza totale necessaria per gestire il trap, eseguire l'I/O da disco, aggiornare le tabelle e riavviare l'istruzione, espressa tipicamente in millisecondi (\\(\text{ms}\\)) o microsecondi (\\(\mu\text{s}\\)).

#### Esempio Numerico e Calcolo Completo (dal Testo Ufficiale)
Dati forniti nel libro di testo:
- Tempo di accesso alla memoria \\(ma = 200 \text{ ns}\\).
- Tempo medio di servizio del page fault = \\(8 \text{ ms} = 8.000.000 \text{ ns}\\).

Sostituendo i valori nella formula:
\\[\text{EAT} = (1 - p) \times 200 + p \times 8.000.000 = 200 + (8.000.000 - 200) \times p = 200 + 7.999.800 \times p \text{ [ns]}\\]

**Analisi d'Impatto:**
Se si verifica un page fault ogni 1.000 accessi alla memoria (\\(p = 0,001\\)):
\\[\text{EAT} = 200 + 7.999.800 \times 0,001 = 200 + 7999,8 = 8199,8 \text{ ns} \approx 8,2 \mu\text{s}\\]
Il sistema subisce un rallentamento di un fattore **40** rispetto all'accesso diretto alla RAM.
Per contenere il rallentamento complessivo al di sotto del 10% (\\(\text{EAT} < 220 \text{ ns}\\)), occorre imporre:
\\[200 + 7.999.800 \times p < 220 \implies 7.999.800 \times p < 20 \implies p < 0,0000025\\]
Ovvero, deve verificarsi meno di 1 page fault ogni 400.000 accessi alla memoria.

---

## 10.3 Copia su Scrittura (*Copy-on-Write*, COW)

### Scopo e Problema Risolto
La **Copia su Scrittura** (**Copy-on-Write**, COW) ottimizza la creazione dei processi tramite la system call `fork()`. Senza COW, la chiamata `fork()` dovrebbe duplicare integralmente lo spazio di memoria del processo padre per assegnarlo al processo figlio, operazione estremamente onerosa sia in termini di tempo di CPU che di consumo di RAM.

```
Stato Iniziale (Dopo fork):
 Processo Padre ---> [ Pagina A (R/O) ] <--- Processo Figlio
                     [ Pagina B (R/O) ]
                     [ Pagina C (R/O) ]

Dopo Scrittura su Pagina C da parte del Figlio:
 Processo Padre ---> [ Pagina C (Originale) ]
 Processo Figlio --> [ Copia Pagina C (Modificata) ]
```

### Funzionamento Passo per Passo
1. Alla chiamata di `fork()`, il sistema operativo non duplica le pagine fisiche.
2. Le tabelle delle pagine del padre e del figlio vengono configurate per puntare ai medesimi frame fisici condivisi.
3. Tutte le pagine condivise vengono contrassegnate come **in sola lettura** (*read-only*) sia per il padre che per il figlio.
4. Se uno dei due processi tenta di eseguire un'operazione di scrittura su una pagina condivisa, si verifica una trap hardware di protezione della memoria.
5. Il sistema operativo intercetta la trap, alloca un nuovo frame libero (spesso azzerato tramite *zero-fill-on-demand*), ne copia il contenuto originale, aggiorna la tabella delle pagine del processo che scrive rendendola in lettura/scrittura (*read-write*) e riavvia l'istruzione.

### Meccanismo `vfork()`
La chiamata di sistema `vfork()` costituisce una variante in cui il processo padre viene sospeso e il processo figlio condivide direttamente lo spazio di indirizzamento del padre senza alcuna protezione COW. È progettata unicamente per i casi in cui il figlio chiama immediatamente la funzione `exec()`, evitando del tutto la duplicazione delle tabelle delle pagine.

---

## 10.4 Sostituzione delle Pagine (*Page Replacement*)

### Problema della Sovrallocazione della Memoria (*Over-Allocation*)
Quando la somma degli spazi logici dei processi attivi supera il numero totale di frame fisici liberi, si verifica la **sovrallocazione della memoria** (*over-allocation*). In tal caso, il gestore del page fault non trova alcun frame libero nella lista dei frame per soddisfare una richiesta.

### Procedura Generale e Bit di Modifica (*Dirty Bit*)
Per risolvere la mancanza di frame liberi, il sistema operativo deve eseguire la **sostituzione delle pagine** (*page replacement*), liberando un frame occupato da un altro processo o dallo stesso processo.

```
Procedura di Sostituzione:
1. Trova l'indirizzo della pagina desiderata su disco.
2. Seleziona una pagina VITTIMA mediante l'algoritmo di sostituzione.
3. SE il dirty bit = 1: Scrivi la pagina vittima su disco (Swap-out).
   SE il dirty bit = 0: Ometti la scrittura su disco.
4. Leggi la nuova pagina nel frame liberato (Swap-in).
5. Aggiorna le tabelle delle pagine e riavvia il processo.
```

- **Bit di modifica / Dirty bit** (*modify bit / dirty bit*): registro hardware associato ad ogni frame. Viene impostato a \\(1\\) dalla CPU ogni volta che viene eseguita una scrittura nel frame.
  - Se \\(\text{dirty bit} = 0\\), la pagina in RAM è identica alla sua copia su disco e può essere sovrascritta direttamente senza I/O di scrittura.
  - Se \\(\text{dirty bit} = 1\\), la pagina è stata modificata e deve essere obbligatoriamente scritta su disco (*swap-out*) prima di poter riutilizzare il frame.

---

### Algoritmi di Sostituzione delle Pagine (*Page-Replacement Algorithms*)

Per valutare la bontà di un algoritmo di sostituzione si utilizza una **stringa di riferimento** (*reference string*), definita come la sequenza temporale dei numeri di pagina cui la CPU accede durante l'esecuzione.

Nei seguenti esempi di simulazione, consideriamo la **stringa di riferimento ufficiale** riportata nel testo:

\\[\text{Stringa di riferimento: } 7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 0, 3, 2, 1, 2, 0, 1, 7, 0, 1 \quad \text{con } 3 \text{ frame fisici available}\\]

---

#### 1. FIFO (First-In, First-Out)
- **Scopo/Funzionamento**: sostituisce la pagina che risiede in memoria da più tempo, indipendentemente dalla frequenza o dall'ampiezza dei suoi accessi recenti.
- **Struttura Dati**: coda FIFO (*queue*) gestita secondo l'ordine di arrivo dei frame.
- **Simulazione sulla stringa**: per la stringa data con 3 frame, produce **15 page fault**.
- **Anomalia di Belady** (**Belady's Anomaly**): fenomeno paradossale secondo cui, per certi algoritmi di sostituzione (tra cui FIFO), la frequenza di page fault **aumenta** all'aumento del numero di frame fisici assegnati al processo.
  - *Esempio provato di Belady*: considerata la stringa di riferimento \\(1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5\\):
    - Con \\(3\\) frame fisici \\(\implies\\) \\(9\\) page fault.
    - Con \\(4\\) frame fisici \\(\implies\\) \\(10\\) page fault (l'anomalia si manifesta).

```
Traccia d'esecuzione FIFO (3 frame) per 7, 0, 1, 2, 0, 3...
Ref:    7  0  1  2  0  3  0  4  2  3  0  3  0  3  2  1  2  0  1  7  0  1
F1:     7  7  7  2     2     4  4  4  0        0  0  0  0  0  7  7  7
F2:        0  0  0     0     0  2  2  2        2  1  1  1  1  1  0  0
F3:           1  1     3     3  3  3  3        3  3  2  2  2  2  2  1
Fault:  *  *  *  *     *     *  *  *  *        *     *  *        *     *  (Totale: 15)
```

---

#### 2. Algoritmo Ottimale (Optimal Algorithm, OPT / MIN)
- **Scopo/Funzionamento**: sostituisce la pagina che non verrà utilizzata per il più lungo intervallo di tempo nel futuro.
- **Prestazioni**: garantisce in assoluto il minimo numero teorico di page fault per qualsiasi stringa di riferimento e non soffre mai dell'anomalia di Belady.
- **Simulazione sulla stringa**: con 3 frame produce **9 page fault**.
- **Limite**: è inapplicabile nella realtà poiché richiede la conoscenza preventiva del futuro comportamento del processo. Viene impiegato come parametro ideale di confronto (*benchmark*) per misurare la bontà degli altri algoritmi.

```
Traccia d'esecuzione OPT (3 frame):
Ref:    7  0  1  2  0  3  0  4  2  3  0  3  0  3  2  1  2  0  1  7  0  1
F1:     7  7  7  2     2     2               2     2        7
F2:        0  0  0     0     0               0     0        0
F3:           1  1     3     4               3     1        1
Fault:  *  *  *  *     *     *               *     *        *           (Totale: 9)
```

---

#### 3. LRU (Least Recently Used)
- **Scopo/Funzionamento**: approssima l'algoritmo ottimale basandosi sulla località temporale: sostituisce la pagina che non è stata utilizzata da più tempo rispetto all'istante attuale.
- **Simulazione sulla stringa**: con 3 frame produce **12 page fault**.
- **Proprietà**: appartiene alla classe degli **algoritmi a pila** (*stack algorithms*), per i quali si dimostra che l'insieme di pagine presenti in memoria con \\(n\\) frame è sempre un sottoinsieme di quelle presenti con \\(n+1\\) frame; pertanto **LRU non soffre mai dell'anomalia di Belady**.
- **Implementazioni Hardware**:
  1. **Contatori** (*counters*): ogni voce della tabella delle pagine ha un registro logico temporale. La CPU aggiorna il contatore copiando il valore del clock di sistema a ogni accesso. La sostituzione richiede una ricerca lineare \\(O(N)\\) nella tabella per individuare il valore minimo.
  2. **Pila/Stack** (*stack*): si mantiene una lista doppiamente concatenata di numeri di pagina. Ogni volta che si accede a una pagina, essa viene estratta dalla sua posizione e spostata in cima alla pila. Non occorre alcuna ricerca per la sostituzione: la pagina in fondo alla pila è la vittima LRU (\\(O(1)\\)). Ogni aggiornamento richiede la modifica di 6 puntatori.

---

#### 4. Algoritmi di Approssimazione di LRU (*LRU Approximation*)
Poiché le implementazioni hardware di LRU puro risultano complesse e onerose in frequenti context switch, si ricorre a tecniche di approssimazione basate su hardware semplificato.

- **Bit di Riferimento** (*Reference Bit*): l'hardware fornisce 1 bit per ogni pagina, inizialmente impostato a \\(0\\). Quando si accede alla pagina, la CPU imposta il bit a \\(1\\).

##### A. Algoritmo a Seconda Chance / Orologio (*Second-Chance / Clock Algorithm*)
- **Funzionamento passo per passo**: le pagine risiedono in una coda circolare gestita da un puntatore (*lancetta dell'orologio*).
  1. Quando serve un frame, si esamina la pagina indicata dal puntatore.
  2. Se il bit di riferimento è \\(0\\), la pagina viene selezionata come vittima e sostituita.
  3. Se il bit di riferimento è \\(1\\), alla pagina viene concessa una **seconda chance**: il suo bit viene azzerato (\\(1 \to 0\\)), il puntatore avanza alla pagina successiva della coda circolare e il processo si ripete.
  - *Caso limite*: se tutti i bit sono a \\(1\\), la lancetta compie un intero giro azzerando tutti i bit e riducendosi ad una sostituzione strettamente FIFO.

##### B. Algoritmo a Seconda Chance Migliorato (*Enhanced Second-Chance Algorithm*)
Combina il **bit di riferimento** (\\(r\\)) e il **bit di modifica/dirty** (\\(m\\)) formando una coppia ordinata \\((r, m)\\) e suddividendo le pagine in quattro classi di priorità di sostituzione:

1. **Classe \\((0, 0)\\)**: *non usata recentemente, non modificata* \\(\implies\\) **Migliore vittima** (nessun I/O richiesto).
2. **Classe \\((0, 1)\\)**: *non usata recentemente, modificata* \\(\implies\\) Scelta secondaria (richiede scrittura su disco prima della sostituzione).
3. **Classe \\((1, 0)\\)**: *usata recentemente, pulita* \\(\implies\\) Probabile riutilizzo a breve.
4. **Classe \\((1, 1)\\)**: *usata recentemente, modificata* \\(\implies\\) Peggiore vittima.

Il sistema esegue scansionando la coda circolare analogamente al Clock, selezionando la prima pagina incontrata appartenente alla classe non vuota di livello più basso.

---

#### 5. Algoritmi Basati sul Conteggio (*Counting-Based Algorithms*)
Si mantiene un contatore del numero totale di riferimenti eseguiti su ciascuna pagina:
- **Meno Utilizzato Frequente** (**Least Frequently Used**, LFU): sostituisce la pagina con il contatore più basso, ipotizzando che la pagina meno usata sia la meno utile.
  - *Problema*: una pagina usata intensamente nella fase iniziale di un programma mantiene un contatore elevato anche quando non serve più.
- **Più Utilizzato Frequente** (**Most Frequently Used**, MFU): sostituisce la pagina con il contatore più alto, ipotizzando che le pagine con contatori bassi siano state caricate di recente e debbano ancora svolgere la loro funzione.

---

#### 6. Algoritmi con Buffer di Pagine (*Page-Buffering Algorithms*)
Mantenimento di un pool fisso di frame liberi gestiti in background. Quando si verifica un page fault, la nuova pagina viene letta immediatamente in un frame libero dal pool prima che la pagina vittima sia stata scritta su disco. Successivamente, la pagina vittima viene scritta su disco e il suo frame viene reinserito nel pool libero.

---

### Tabella Comparativa degli Algoritmi di Sostituzione delle Pagine

| Algoritmo | Criterio di Selezione Vittima | Anomalia di Belady | Complessità HW / Overhead | Efficienza / Tasso Page Fault |
| :--- | :--- | :--- | :--- | :--- |
| **FIFO** | Pagina residente da più tempo | **Sì** (presente) | Minima (gestione coda) | Scarsa |
| **Ottimale (OPT)** | Pagina non usata per il tempo più lungo nel futuro | **No** (assente) | Impossibile (teorico) | Ottima (massima teorica) |
| **LRU** | Pagina non usata da più tempo nel passato | **No** (algoritmo a pila) | Elevata (hardware o pila) | Elevata |
| **Second Chance (Clock)** | Primo frame con bit di riferimento \\(= 0\\) in coda circolare | **Sì** (comportamento FIFO nel caso peggiore) | Bassa (1 bit di riferimento) | Buona (approssima LRU) |
| **Enhanced Second Chance** | Classe \\((r, m)\\) di livello più basso | **Sì** | Bassa (2 bit: \\(r\\) e \\(m\\)) | Ottima approssimazione reale |
| **LFU / MFU** | Frequenza totale di accessi minima/massima | **Sì** | Media (contatori) | Scarsa nei cambi di fase |

---

## 10.5 Allocazione dei Frame (*Allocation of Frames*)

### Numero Minimo di Frame per Processo
Esiste un numero minimo di frame fisici allocabili a ciascun processo, dettato dall'architettura dell'insieme delle istruzioni (ISA) del processore. Ad esempio, se un'istruzione di macchina necessita di due operandi in memoria posti su pagine diverse oltre alla pagina dell'istruzione stessa, il sistema deve garantire un minimo di 3 frame simultanei.

### Algoritmi di Allocazione Fissa (*Fixed Allocation*)
Dato un numero totale di \\(m\\) frame fisici liberi e \\(n\\) processi nell'ambiente di esecuzione:

1. **Allocazione Uguale** (*Equal Allocation*):
   Ogni processo riceve una quota identica pari a:
   \\[a_i = \frac{m}{n}\\]
   I frame rimanenti vengono mantenuti nel pool di buffer liberi.

2. **Allocazione Proporzionale** (*Proportional Allocation*):
   Distribuisce i frame in proporzione alla dimensione logica del processo.

\\[\text{Formula: } a_i = \frac{s_i}{S} \times m\\]

**Simboli:**
- \\(s_i\\): dimensione dello spazio di indirizzamento logico del processo \\(p_i\\).
- \\(S = \sum s_i\\): somma complessiva delle dimensioni logiche di tutti i processi.
- \\(m\\): numero totale dei frame disponibili in memoria fisica.
- \\(a_i\\): numero di frame allocati al processo \\(p_i\\).

*Esempio dal testo:* con \\(m = 64\\) frame liberi, un processo \\(p_1\\) con \\(s_1 = 10\\) e un processo \\(p_2\\) con \\(s_2 = 127\\) (\\(S = 137\\)):
- \\(a_1 = \frac{10}{137} \times 64 \approx 4\\) frame.
- \\(a_2 = \frac{127}{137} \times 64 \approx 57\\) frame.

---

### Allocazione con Priorità (*Priority Allocation*)
L'allocazione proporzionale usa la dimensione dei processi; l'**allocazione con priorità** adotta lo schema di proporzionalità basandosi sulla priorità di scheduling del processo. Se un processo ad alta priorità subisce un page fault, può rimpiazzare frame appartenenti a processi con priorità inferiore.

### Sostituzione Globale vs Locale (*Global vs Local Replacement*)
- **Sostituzione Globale** (*Global Replacement*): un processo in page fault può selezionare un frame vittima all'interno dell'intero insieme dei frame di memoria, sottraendolo anche ad altri processi.
  - *Vantaggi*: elevato throughput di sistema, più comune nei sistemi operativi generici.
  - *Svantaggi*: il tempo di esecuzione di un processo varia fortemente a seconda del carico globale.
- **Sostituzione Locale** (*Local Replacement*): ogni processo può selezionare frame vittime unicamente dall'insieme di frame a lui preventivamente allocati.
  - *Vantaggi*: prestazioni e tempi di esecuzione stabili e prevedibili per il singolo processo.
  - *Svantaggi*: possibile sottoutilizzo o frammentazione della memoria complessiva.

### Memoria NUMA (*Non-Uniform Memory Access*)
Sui sistemi **NUMA** (*Non-Uniform Memory Access*), il tempo di accesso alla RAM varia a seconda di quale scheda di CPU/nodo hardware accede a quale banco di memoria. L'allocatore di frame deve implementare la località hardware allocando pagine fisiche sul banco direttamente collegato al socket della CPU dove il thread è schedulato (es. *lgroup* o *latency group* in Solaris).

---

## 10.6 Thrashing (Paginazione Frenetica)

### Causa del Thrashing e Dinamica Sistemica
Il **thrashing** (o *paginazione frenetica*) è la condizione patologica in cui un processo o il sistema operativo spende più tempo nell'esecuzione di operazioni di I/O per lo *swap* delle pagine su disco che nell'effettiva esecuzione delle istruzioni di codice.

```
               [Aumento Grado Multiprogrammazione]
                               |
                               v
             [Frame Insufficienti per i Processi]
                               |
                               v
                     [Page Fault Frequenti]
                               |
                               v
               [Coda I/O Disco satura (Swapping)]
                               |
                               v
                   [Crollo Utilizzo della CPU]
                               |
                               v
           [L'OS aumenta il grado di multiprogrammazione]
                               |
                      (CIRCOLO VIZIOSO)
```

**Dinamica della causa:**
Se a un processo viene allocato un numero di frame inferiore alla dimensione della sua località d'esecuzione corrente, esso genera continui page fault. Sostituendo pagine che verranno riafferrate immediatamente dopo, la coda di I/O del disco di paginazione si satura. L'utilizzo della CPU crolla verso zero. Il scheduler a lungo termine dell'OS rileva la CPU scarica ed errando interpreta il fatto introducendo nuovi processi nel sistema (aumentando il grado di multiprogrammazione), aggravando ulteriormente la carenza di frame e paralizzando completamente l'elaboratore.

---

### Modello del Working-Set (*Working-Set Model*)

Il **modello del working-set** previene il thrashing basandosi sul **principio di località** (*locality model*), secondo cui l'esecuzione di un programma migra da una località all'altra (insiemi di pagine usate insieme).

```
Evoluzione del Working Set nel tempo:
          Frequenza
          Page Faults
              ^
              |      /\            /\
              |     /  \          /  \
              |    /    \________/    \________
              +-----------------------------------> Tempo
                 [Nuova Località] [Fase Stabile]
```

#### Definizioni Formali e Formule
- **Finestra del working-set** (\\(\Delta\\), *working-set window*): parametro fisso espresso come numero costante di riferimenti a pagina più recenti.
- **Working-set del processo \\(P_i\\)** (\\(WSS_i\\), *Working-Set Size*): l'insieme delle pagine distinte参照ate dal processo \\(P_i\\) all'interno dell'ultima finestra temporale \\(\Delta\\).

\\[\text{Domanda Totale di Frame: } D = \sum_{i} WSS_i\\]

**Gestione del Thrashing:**
- Se \\(D > m\\) (dove \\(m\\) è il totale dei frame fisici disponibili), la memoria è insufficiente e si verificherà thrashing.
- **Strategia dell'OS**: se \\(D > m\\), il sistema sospende (*swaps out*) un intero processo, ne libera tutti i frame assegnandoli ai processi con working-set incompleti.

---

### Frequenza dei Page Fault (*Page-Fault Frequency*, PFF)

La tecnica della **frequenza dei page fault** (**Page-Fault Frequency**, PFF) stabilisce un controllo diretto sul thrashing monitorando la frequenza con cui ogni processo genera page fault.

```
Frequenza
Page Fault
   ^
   |   Aumenta allocazione frame
---|----------------------------- Limite Superiore (Upper Bound)
   |    [ ZONA ACCETTABILE ]
---|----------------------------- Limite Inferiore (Lower Bound)
   |   Riduci allocazione frame
   +-------------------------------------> Numero di Frame Allocati
```

- **Funzionamento**:
  - Si fissa un **limite superiore** (*upper bound*) e un **limite inferiore** (*lower bound*) per il tasso di page fault desiderato.
  - Se il tasso effettivo di page fault di un processo supera il limite superiore, gli si assegna un nuovo frame libero.
  - Se il tasso di page fault scende al di sotto del limite inferiore, gli viene sottratto un frame libero.
  - Se il tasso supera il limite superiore e non vi sono frame liberi, si sospende un processo liberandone la memoria.

---

## 10.7 File Mappati in Memoria (*Memory-Mapped Files*)

### Scopo e Meccanismo \\(mmap\\)
La mappatura dei file in memoria (*memory-mapping*) consente di trattare l'I/O su file alla stregua di ordinari accessi alla memoria RAM. Utilizzando la system call `mmap()`, un blocco di file su disco viene associato direttamente a una porzione dello spazio di indirizzamento logico del processo.

### Operatività e Vantaggi
- Le letture e le scritture sul file avvengono tramite istruzioni di memoria (`MOV`, `STORE`) invece che mediante sequenze ripetute di system call `read()` e `write()`.
- Il caricamento iniziale sfrutta la paginazione su richiesta (*demand paging*).
- Più processi possono mappare il medesimo file per realizzare un'architettura ad alta velocità di **memoria condivisa** (*shared memory*).

---

## 10.8 Allocazione della Memoria del Kernel (*Allocating Kernel Memory*)

La memoria destinata al kernel viene allocata da un pool libero distinto da quello degli utenti, per due motivi primari:
1. Le strutture dati del kernel (PCB, buffer di I/O, tabelle delle pagine) hanno dimensioni variabili e sono spesso inferiori alla dimensione di una pagina.
2. Molti dispositivi hardware necessitano di memoria **fisicamente contigua** per operare direttamente via DMA (Direct Memory Access).

---

### 1. Sistema Buddy (*Buddy System*)

- **Scopo**: allocatore che soddisfa richieste di memoria fisicamente contigua tramite blocchi di dimensione pari a potenze di 2 (\\(2^k\\)).
- **Funzionamento passo per passo**:
  1. Le allocazioni vengono arrotondate per eccesso alla più vicina potenza di 2.
  2. Se non è disponibile un blocco della dimensione richiesta, un blocco libero di dimensione superiore viene diviso in due metà identiche chiamate **buddy** (*gemelli*).
  3. La divisione prosegue ricorsivamente fino a ottenere la potenza di 2 della dimensione cercata.
  4. Quando un blocco viene liberato, l'allocatore verifica se il suo *buddy* è anch'esso libero: in caso affermativo, li ricompatta prontamente in un unico blocco di dimensione doppia (**coalescing**).

```
Allocatore Buddy (Esempio 256 KB per richiesta di 21 KB -> arrotondata a 32 KB):

[                     Segmento Contiguo 256 KB                     ]
                                   |
              +--------------------+--------------------+
              | 128 KB AL          | 128 KB AR          |
              +---------+----------+--------------------+
                        |
            +-----------+-----------+
            | 64 KB BL  | 64 KB BR  |
            +-----+-----+-----------+
                  |
        +---------+---------+
        | 32 KB CL| 32 KB CR|  <-- Allocato 32 KB CL per la richiesta da 21 KB
        +---------+---------+
```

- **Vantaggi**: il ricompatta (*coalescing*) dei blocchi *buddy* contigui è istantaneo (\\(O(1)\\)).
- **Svantaggi**: causa **frammentazione interna** (*internal fragmentation*) consistente (es. una richiesta di 33 KB richiede l'allocazione di un blocco di 64 KB, sprecando 31 KB).

---

### 2. Allocatore Slab (*Slab Allocator*)

- **Scopo**: elimina la frammentazione interna gestendo le strutture dati del kernel di dimensione fissa (es. descrittori di processo `struct task_struct`, inodi, semafori).
- **Definizioni**:
  - **Slab**: costituita da una o più pagine fisicamente contigue.
  - **Cache**: struttura costituita da una o più slab che memorizza unicamente istanze di un singolo tipo di oggetto kernel (es. una cache per `struct task_struct`, una per gli inodi).

```
               +--------------------------------------+
               |    CACHE (es. struct task_struct)    |
               +------------------+-------------------+
                                  |
            +---------------------+---------------------+
            |                                           |
            v                                           v
    +---------------+                           +---------------+
    |  SLAB PIENA   |                           | SLAB PARZIALE |
    | [Usato][Usato]|                           | [Usato][LIBERO|
    +---------------+                           +-------+-------+
                                                        |
                                                        +---> Assegnato per nuova istanza
```

- **Stati di una Slab**:
  1. **Piena** (*Full*): tutti gli oggetti memorizzati nella slab sono allocati.
  2. **Vuota** (*Empty*): tutti gli oggetti della slab sono liberi.
  3. **Parziale** (*Partial*): la slab contiene sia oggetti usati che liberi.
- **Algoritmo**: alla richiesta di memorizzare un nuovo oggetto kernel, l'allocatore cerca uno spazio libero prima in una slab *parziale*; se assente, attinge ad una slab *vuota*; se assente, alloca una nuova slab.
- **Varianti Linux**:
  - **SLAB**: allocatore tradizionale con code per CPU.
  - **SLOB** (*Simple List of Blocks*): variante minimale per sistemi embedded con RAM fortemente limitata.
  - **SLUB**: versione ottimizzata e priva di overhead di code per CPU, standard nei moderni sistemi Linux.

---

### Tabella Comparativa: Buddy System vs Slab Allocator

| Caratteristica | Sistema Buddy (*Buddy System*) | Allocatore Slab (*Slab Allocator*) |
| :--- | :--- | :--- |
| **Unità di Allocazione** | Potenze di 2 (\\(2^k\\) pagine) | Oggetti kernel di dimensione fissa |
| **Frammentazione Interna** | Elevata | Assente (oggetti adattati esattamente alla dimensione) |
| **Contiguità Fisica** | Sempre contigua (potenze di 2) | Contigua per slab |
| **Coalescing / Ricompattamento** | Rapido mediante *buddy* adiacenti | Non necessario (riutilizzo di istanze pre-allocate) |
| **Scopo Primario** | Allocazioni di grandi blocchi contigui (I/O DMA) | Allocazione frequente di strutture dati kernel piccoline |

---

## 10.9 Altre Considerazioni (*Other Considerations*)

### Prepaginazione (*Prepaging*)
La **prepaginazione** (*prepaging*) è la tecnica progettata per limitare l'elevato numero di page fault iniziali che si registrano all'avvio o al ripristino di un processo da sospensione. Il sistema operativo alloca e carica simultaneamente in memoria la pagina richiesta e un insieme di pagine adiacenti probabili, prima che vengano参照ate.

### Dimensione della Pagina (*Page Size*)
I progettisti hardware e OS valutano molteplici fattori nel determinare la dimensione della pagina (da \\(2^{12} = 4096 \text{ byte}\\) a \\(2^{22} \text{ byte}\\)):
- *Pagine Piccole*: riducono la frammentazione interna, ma aumentano drammaticamente la dimensione delle tabelle delle pagine.
- *Pagine Grandi*: riducono la dimensione delle tabelle delle pagine e l'overhead di I/O su disco, ma aumentano la frammentazione interna.

### Portata del TLB (*TLB Reach*)
La **portata del TLB** (**TLB Reach**) misura la quantità totale di memoria virtuale accessibile direttamente attraverso le voci memorizzate nel Translation Lookaside Buffer.

\\[\text{TLB Reach} = (\text{Dimensione del TLB}) \times (\text{Dimensione della Pagina})\\]

Se il working-set di un processo supera la portata del TLB, si verificano frequenti interruzioni per **miss del TLB**. Per ovviare a questo problema, i moderni sistemi operativi supportano **dimensioni di pagina multiple** (es. pagine standard da 4 KB e *Huge Pages* da 2 MB o 1 GB).

### Tabella delle Pagine Invertita (*Inverted Page Table*)
Riduce drasticamente lo spazio occupato memorizzando una sola voce per ogni frame fisico reale della RAM, anziché una voce per ogni pagina logica del processo. Ogni voce traccia la coppia \\(\langle \text{process-id}, \text{page-number} \rangle\\).

### Struttura del Programma (*Program Structure*)
La disposizione dei dati e l'ordine di scansione dei vettori determinano drasticamente le prestazioni.
*Esempio*: considerata una matrice \\(A\\) memorizzata per righe:
- La scansione *per righe* genera un numero minimo di page fault.
- La scansione *per colonne* salta da una pagina all'altra ad ogni iterazione, causando fino a \\(1024 \times 1024\\) page fault.

### Interblocco di I/O e Blocco delle Pagine (*I/O Interlock / Page Locking*)
Quando una pagina partecipa ad una spedizione I/O gestita da un dispositivo DMA, non deve mai essere selezionata come vittima di rimpiazzo e scambiata su disco. Per evitare questo, si applica un **blocco della pagina** (*page locking* o *pinning*), impostando un bit di blocco (**lock bit**) che impedisce temporaneamente la sostituzione.

---

## 10.10 Esempi di Sistemi Operativi (*Operating System Examples*)

- **Linux**: adotta paginazione su richiesta pura, Copy-on-Write (`fork`), file mappati in memoria via `mmap`, allocatore SLUB per la memoria del kernel e gestione del rimpiazzo basata su due liste di pagine (Active list ed Inactive list, che approssimano LRU).
- **Solaris**: implementa la gestione della memoria con gruppi di latenza (*lgroup*) sui sistemi NUMA e adotta l'allocatore Slab per le strutture kernel.
- **Windows**: gestisce l'allocazione tramite il modello delle quote di working-set (*working-set trim*) dinamiche per ciascun processo utente.

---

# SEZIONI DI CHIUSURA

## A) Concetti Chiave
1. **Memoria Virtuale**: separazione dello spazio logico dalla memoria fisica per eseguire programmi più grandi della RAM fisica.
2. **Paginazione su Richiesta**: caricamento di una pagina in RAM unicamente quando viene参照ata durante l'esecuzione.
3. **Page Fault**: eccezione hardware generata dall'accesso a una pagina non presente in RAM (\\(bit = i\\)).
4. **Effective Access Time (EAT)**: misura delle prestazioni medie di memoria in funzione della probabilità \\(p\\) di page fault.
5. **Copy-on-Write (COW)**: condivisione in sola lettura delle pagine tra padre e figlio fino alla prima operazione di scrittura.
6. **Bit Dirty / Modify Bit**: registro che indica se una pagina in RAM è stata modificata e necessita di scrittura su disco.
7. **Anomalia di Belady**: aumento paradossale dei page fault all'aumentare dei frame disponibili (presente in FIFO).
8. **Algoritmo LRU**: sostituzione basata sul passato recente, esente da anomalia di Belady poiché algoritmo a pila.
9. **Algoritmo Clock**: approssimazione circolare di LRU basata su bit di riferimento ed eventuale seconda chance.
10. **Allocazione Proporzionale**: distribuzione dei frame fisici basata sulla dimensione relativa dei processi (\\(a_i = \frac{s_i}{S} \times m\\)).
11. **Thrashing**: paralisi del sistema causa un'eccessiva attività di swapping dovuta a carenza di frame.
12. **Working-Set Model**: prevenzione del thrashing basata sul principio di località e sulla finestra temporale \\(\Delta\\).
13. **Page-Fault Frequency (PFF)**: controllo del thrashing basato su soglie superiori ed inferiori di page fault.
14. **Buddy System**: allocatore kernel per potenze di 2 con scomposizione e ricompattamento (*coalescing*).
15. **Slab Allocator**: allocatore kernel privo di frammentazione interna strutturato in cache di oggetti fissi.

---

## B) Collegamenti con Altri Argomenti del Corso

- **Capitolo 9 (Memoria Centrale)**: la memoria virtuale estende i concetti di paginazione, MMU, tabelle delle pagine e registri base/limite introducendo la gestione dello spazio di swap.
- **Capitolo 3 (Processi)**: la creazione dei processi tramite `fork()` dipende strettamente dall'ottimizzazione Copy-on-Write (COW), e la struttura dati PCB gestisce le informazioni sulle tabelle delle pagine.
- **Capitolo 5 (Scheduling della CPU)**: il thrashing provoca il crollo dell'utilizzo della CPU e trae in inganno lo scheduler a lungo termine, che incrementa erroneamente il grado di multiprogrammazione.
- **Capitolo 12 (Sistemi di I/O)**: le operazioni DMA richiedono la contiguità fisica e il blocco delle pagine (*page locking / pinning*) per evitare errori durante lo swap.

---

## C) Possibili Domande d'Esame

### Domande Teoriche
1. Si definisca la paginazione su richiesta e si descriva nel dettaglio la sequenza di passi eseguita dal sistema operativo alla pressione di un trap per page fault.
2. Che cos'è l'anomalia di Belady? Quali algoritmi ne sono affetti e per quale motivo matematico gli algoritmi a pila ne sono esenti?
3. Si spieghi il funzionamento dell'algoritmo di sostituzione delle pagine a Seconda Chance Migliorato (*Enhanced Second-Chance*), descrivendo il significato delle quattro classi $(r, m)$.
4. Si descriva il fenomeno del Thrashing, illustrandone le cause scatenanti e spiegando come il modello del Working-Set permetta di prevenirlo.
5. Si mettano a confronto il Sistema Buddy e l'Allocatore Slab per la memoria del kernel, evidenziando vantaggi, svantaggi e gestione della frammentazione.

---

### Esercizi Tipo (senza soluzione)

#### Esercizio 1: Calcolo EAT e Tasso Massimo di Page Fault
Un sistema adotta la paginazione su richiesta con un tempo di accesso alla memoria fisica $ma = 100 \text{ ns}$. La gestione di un page fault richiede $8 \text{ ms}$ se la pagina vittima è pulita, e $20 \text{ ms}$ se la pagina è modificata (\\(dirty bit = 1\\)). Sapendo che la pagina sostituita risulta modificata nel $70\%$ dei casi, si calcoli il tasso massimo tollerabile di page fault $p$ affinché il tempo di accesso effettivo (EAT) non superi $200 \text{ ns}$.

#### Esercizio 2: Tracciamento degli Algoritmi di Sostituzione Pagine
Data la seguente stringa di riferimento ai numeri di pagina:
$$1, 2, 3, 4, 2, 1, 5, 6, 2, 1, 2, 3, 7, 6, 3, 2, 1, 2, 3, 6$$
Si simuli il comportamento e si calcoli il numero totale di page fault ipotizzando una disponibilità di **4 frame fisici inizialmente vuoti**, per i seguenti algoritmi:
a) FIFO
b) Optimal (OPT)
c) LRU
d) Second-Chance (Clock)

#### Esercizio 3: Allocazione dei Frame nel Sistema Buddy
Ipotizzando di disporre di un blocco di memoria fisica contigua iniziale di $1024 \text{ KB}$ gestito tramite Sistema Buddy (*Buddy System*), si rappresenti l'albero di allocazione della memoria risultante dall'esecuzione in sequenza delle seguenti richieste:
1. Richiesta $A$: $70 \text{ KB}$
2. Richiesta $B$: $35 \text{ KB}$
3. Richiesta $C$: $250 \text{ KB}$
4. Rilascio della richiesta $A$
5. Richiesta $D$: $100 \text{ KB}$
