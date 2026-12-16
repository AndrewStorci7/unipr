##### Capitolo 4:
15. Quando si crea un thread vengono condivise le seguenti risorse: heap, stack e memoria condivisa. La diffrenza tra processo e thread e' esattamente questa: quando viene creato un processo figlio viene creato un nuovo stack ed un nuovo heap, mentre i thread condividono quello spazio.
16. I thread a livello utente sono gestiti dal programmatore e possono essere implementati tramite librerie esterne, mentre i thread a livello kernel sono generati e gestiti dal sistema operativo. E' preferibile utilizzare i thread a livello utente per le applicazioni utenti (e per istruzioni che non toccano direttamente il kernel), mentre conviene usare gli altri per operazioni lato kernel
17. b, c
18. Si e' possibile avere **concorrenza** senza **parallelismo** perche' per esempio nei sistemi ad un solo core e' possibile che due thread siano concorrenti (ovvero che si altrnano), dato che esiste un solo core, non e' possibile avere parallelismo tra piu' thread.

##### Capitolo 5:
19. lo scheduling della CPU con prelazione significa che i processi con maggior "importanza" possono essere avviati prima di quelli che sono meno "importanti"; uno scheduling della CPU senza prelazione invece, tratta tutti i processi allo stesso modo
20. Non lo so
21. Non lo so
22. Non lo so

##### Capitolo 6:
23. il problema della sezione critica e' il problema che si verifica quando una porzione del codice che e' condivisa tra piu' thread non e' gestita e potrebe causare una `race-condition`, ovvero, che piu' thread modifichino ed accedino alla sezione critica, generando un comportamento e un risultato indefinito. I 3 requisiti fondamentali che ogni soluzione deve soddisfare sono: mutua esclusione, stop-and-wait, e l'ultima mi sfugge
24. perche' disabilitando le interruzione comprometterebbe il comportamento di tutto il sistema operativo
25. Non lo so

## Correzzione offerta da NotebookLM

Ecco la valutazione delle tue risposte per le domande dei Capitoli 4, 5 e 6, seguita dall'analisi dettagliata degli errori, delle imprecisioni e delle risposte non date.

---

### 📊 Tabella Riassuntiva delle Valutazioni

| Capitolo | N. | Argomento Domanda | Voto | Esito |
| :--- | :---: | :--- | :---: | :---: |
| **Capitolo 4** | **15** | Risorse allocate per Thread vs Processo | **3.5 / 10** | ❌ Insufficiente |
| | **16** | Thread utente vs Thread kernel | **5.0 / 10** | ❌ Insufficiente |
| | **17** | Componenti dello stato condivisi tra thread | **10 / 10** |  Eccellente |
| | **18** | Concorrenza vs Parallelismo | **9.5 / 10** |  Ottimo |
| **Capitolo 5** | **19** | Scheduling con prelazione vs senza prelazione | **2.0 / 10** | ❌ Insufficiente |
| | **20** | Cambi di contesto per I/O-bound e CPU-bound | **0.0 / 10** | ❌ Non risposta |
| | **21** | Algoritmi di scheduling e Starvation | **0.0 / 10** | ❌ Non risposta |
| | **22** | Contesa per la CPU: PCS vs SCS | **0.0 / 10** | ❌ Non risposta |
| **Capitolo 6** | **23** | Sezione critica e i 3 requisiti fondamentali | **5.0 / 10** | ❌ Insufficiente |
| | **24** | Disabilitazione interruzioni in monoprocessore | **5.0 / 10** | ❌ Insufficiente |
| | **25** | Disabilitazione interruzioni in multiprocessore | **0.0 / 10** | ❌ Non risposta |

**Media Complessiva:** **3.6 / 10** (*Gravemente insufficiente a causa delle molte domande non risposte e di alcuni errori concettuali importanti*).

---

### ❌ Spiegazione Dettagliata delle Risposte Insufficienti e Omesse (< 6/10)

#### **1. Domanda 15 (Voto: 3.5 / 10)**
* **Cosa mancava / Errore:** Hai affermato che lo **stack** viene condiviso tra i thread. Questo è un errore grave: **lo stack NON è condiviso!**
* **Spiegazione dettagliata:**
  * **Risorse allocate a un Thread (private):** Ciascun thread possiede un proprio **Thread ID**, il valore dei **registri della CPU**, il **Program Counter (PC)** e uno **stack locale privato** (utilizzato per le chiamate a funzione e le variabili locali).
  * **Risorse condivise tra Thread:** I thread appartenenti allo stesso processo condividono il **segmento di codice**, il **segmento dati (variabili globali)**, la **memoria Heap** e le risorse del sistema operativo (es. file aperti).
  * **Differenza con un Processo:** Quando si crea un nuovo processo, viene generato un nuovo spazio di indirizzamento completamente isolato e protetto (con proprie sezioni codice, dati, heap e stack).

---

#### **2. Domanda 16 (Voto: 5.0 / 10)**
* **Cosa mancava / Errore:** Hai indicato che i thread utente "sono gestiti dal programmatore" e che i thread kernel si usano solo per operazioni del kernel, trascurando il comportamento su sistemi multicore e i blocchi del processo.
* **Spiegazione dettagliata:**
  * **Thread a livello utente (*user threads*):** Sono gestiti sopra il kernel da una libreria software nello spazio utente senza il supporto diretto del sistema operativo. Vantaggio: creazione e cambio di contesto veloci. Svantaggio: se un thread effettua una chiamata di sistema bloccante, **l'intero processo si blocca** (nel modello Many-to-One) e non possono sfruttare il parallelismo reale su più core.
  * **Thread a livello kernel (*kernel threads*):** Sono gestiti direttamente dal sistema operativo. Se un thread si blocca, il kernel può schedularne un altro del medesimo processo. Sono **indispensabili nelle moderne applicazioni multithread utente su architetture multicore**.

---

#### **3. Domanda 19 (Voto: 2.0 / 10)**
* **Cosa mancava / Errore:** Hai confuso lo scheduling con prelazione con lo **scheduling a priorità**. La prelazione non definisce l'"importanza" del processo, ma la modalità con cui la CPU viene tolta a un processo in esecuzione.
* **Spiegazione dettagliata:**
  * **Scheduling SENZA prelazione (*non-preemptive* / cooperativo):** Quando a un processo viene assegnata la CPU, la detiene finché non la rilascia spontaneamente (ad esempio perché richiede un'operazione di I/O, entra in attesa o termina).
  * **Scheduling CON prelazione (*preemptive*):** Il kernel può **interrompere forzatamente** un processo in esecuzione sulla CPU in qualsiasi momento (ad esempio allo scadere del quanto di tempo in Round-Robin o all'arrivo di un processo con priorità più alta) per riassegnare la CPU a un altro processo.

---

#### **4. Domanda 20 (Voto: 0.0 / 10)**
* **Cosa mancava / Errore:** Domanda lasciata in bianco ("Non lo so").
* **Spiegazione dettagliata:**
  * **Programmi I/O-bound:** Eseguono brevi sequenze di calcolo seguite da frequenti richieste di I/O. Ogni volta che richiedono I/O si bloccano da soli, cedendo la CPU \\(\rightarrow\\) per essi è più probabile un **cambio di contesto volontario**.
  * **Programmi CPU-bound:** Utilizzano la CPU per calcoli intensivi e lunghi. Tendono a consumare interamente il quanto di tempo assegnato finché il timer interrupt del sistema non li interrompe \\(\rightarrow\\) per essi è più probabile un **cambio di contesto involontario**.

---

#### **5. Domanda 21 (Voto: 0.0 / 10)**
* **Cosa mancava / Errore:** Domanda lasciata in bianco ("Non lo so").
* **Spiegazione dettagliata:**
  * L'attesa indefinita (*starvation*) si verifica quando un processo pronto per l'esecuzione rimane bloccato nella *ready queue* a tempo indeterminato perché altri processi gli passano costantemente avanti.
  * Gli algoritmi soggetti a starvation sono **Shortest-Job-First (SJF)** (opzione **b**, se continuano ad arrivare processi più brevi) e lo **Scheduling per priorità** (opzione **d**, se continuano ad arrivare processi con priorità più elevata). La soluzione tipica a questo problema è l'**aging** (invecchiamento).

---

#### **6. Domanda 22 (Voto: 0.0 / 10)**
* **Cosa mancava / Errore:** Domanda lasciata in bianco ("Non lo so").
* **Spiegazione dettagliata:**
  * **PCS (*Process-Contention Scope*):** La contesa per l'uso della CPU avviene internamente tra i thread a livello utente appartenenti al **medesimo processo** (gestita dalla libreria dei thread nei modelli Many-to-One e Many-to-Many).
  * **SCS (*System-Contention Scope*):** La contesa avviene tra **tutti i thread a livello kernel dell'intero sistema** per aggiudicarsi la CPU fisica (gestita direttamente dallo scheduler del sistema operativo).

---

#### **7. Domanda 23 (Voto: 5.0 / 10)**
* **Cosa mancava / Errore:** Hai inventato il termine "stop-and-wait" come requisito e ne hai dimenticato un altro.
* **Spiegazione dettagliata:** I 3 requisiti fondamentali per risolvere il problema della sezione critica sono:
  1. **Mutua Esclusione (*Mutual Exclusion*):** Se un processo è in esecuzione nella sua sezione critica, nessun altro processo può eseguire la propria sezione critica.
  2. **Progresso (*Progress*):** Se nessun processo è nella sezione critica e vi sono processi che desiderano entrarvi, la scelta del processo che vi entrerà non può essere rinviata all'infinito.
  3. **Attesa Limitata (*Bounded Waiting*):** Deve esistere un limite al numero di volte in cui altri processi possono accedere alla sezione critica dopo che un processo ha fatto richiesta di entrarvi, prima che tale richiesta venga soddisfatta.

---

#### **8. Domanda 24 (Voto: 5.0 / 10)**
* **Cosa mancava / Errore:** Risposta troppo generica. Mancava il riferimento fondamentale alla **modalità kernel/privilegiata** e al rischio di **monopolio della CPU**.
* **Spiegazione dettagliata:** Disabilitare le interruzioni è un'istruzione privilegiata eseguibile solo in modalità kernel. Se si permettesse alle applicazioni utente di disabilitare gli interrupt, un programma utente errato (es. con un ciclo infinito) o malevolo potrebbe disattivare le interruzioni e **prendere il controllo completo della CPU senza restituirla mai più**, bloccando l'intero sistema operativo.

---

#### **9. Domanda 25 (Voto: 0.0 / 10)**
* **Cosa mancava / Errore:** Domanda lasciata in bianco ("Non lo so").
* **Spiegazione dettagliata:**
  * In un sistema multiprocessore/multicore, disabilitare le interruzioni su un singolo core **non impedisce agli altri core di continuare ad eseguire istruzioni in parallelo** e accedere alla memoria condivisa.
  * Disabilitare le interruzioni su tutti i core richiederebbe l'invio di messaggi inter-processore con un **sovraccarico di prestazioni (overhead) inaccettabile**. Per questo motivo, nei sistemi multiprocessore la sincronizzazione si affida a istruzioni atomiche hardware (es. `CompareAndSwap`) e **spinlock**.

---

###  Feedback sulle Risposte Sufficienti (>= 6/10)

* **Domanda 17 (10/10):** Perfetta. Heap e variabili globali sono condivisi, mentre registri e stack locale sono privati per ogni thread.
* **Domanda 18 (9.5/10):** Ottima spiegazione della differenza tra l'interleaving nel tempo (concorrenza su singolo core) e l'esecuzione simultanea nello stesso istante (parallelismo su multicore).