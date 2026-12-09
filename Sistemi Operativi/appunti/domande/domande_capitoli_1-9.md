Benvenuto/a! In qualità di docente di Sistemi Operativi, ho selezionato per te **30 domande teoriche** (sia a risposta aperta che a risposta multipla o di ragionamento) estratte direttamente dagli esercizi di fine capitolo del manuale *Sistemi operativi: concetti ed esempi*. 

Per rispettare i tuoi vincoli di studio, la selezione copre esclusivamente i **Capitoli da 1 a 9** (escludendo dal capitolo 10 in poi) e non include progetti pratici né esercizi di scrittura di codice. Le domande presentano vari livelli di difficoltà (Facile, Medio, Difficile) per aiutarti a valutare la tua preparazione e individuare gli argomenti su cui effettuare un ripasso prima di proseguire.

---

### **Capitolo 1: Introduzione**
1. **Domanda a risposta aperta (Livello: Facile)**
   Quali sono i tre scopi principali di un sistema operativo?
2. **Domanda a risposta aperta (Livello: Medio)**
   Qual è la difficoltà principale che deve superare un programmatore nello scrivere un sistema operativo per un ambiente in tempo reale (*real-time*)?
3. **Domanda a risposta multipla (Livello: Facile)**
   Quale delle seguenti istruzioni deve essere eseguita obbligatoriamente in modalità privilegiata (*modalità kernel*)?
   - a) Impostare il timer
   - b) Leggere il clock di sistema
   - c) Cancellare la memoria
   - d) Disattivare le interruzioni
   - e) Accedere a un dispositivo di I/O
4. **Domanda a risposta aperta (Livello: Medio)**
   Qual è lo scopo delle interruzioni (*interrupt*)? Quali differenze vi sono tra un'eccezione (*trap*) e un'interruzione hardware?
5. **Domanda di ordinamento (Livello: Facile)**
   Ordinate le seguenti tipologie di memoria dalla più lenta alla più veloce: *Dischi magnetici, Registri della CPU, Disco ottico, Memoria centrale (RAM), Memoria non volatile (NVM/SSD), Nastri magnetici, Memoria Cache*.

---

### **Capitolo 2: Strutture dei sistemi operativi**
6. **Domanda a risposta aperta (Livello: Facile)**
   Qual è lo scopo fondamentale delle chiamate di sistema (*system call*)?
7. **Domanda a risposta aperta (Livello: Medio)**
   Qual è lo scopo dell'interprete dei comandi (*shell*)? Perché viene solitamente mantenuto separato dal kernel del sistema operativo?
8. **Domanda a risposta aperta (Livello: Medio)**
   Descrivete tre metodi generali utilizzati per passare i parametri da un'applicazione utente al sistema operativo durante l'esecuzione di una *system call*.
9. **Domanda a risposta aperta (Livello: Difficile)**
   Perché nella progettazione di un sistema operativo è auspicabile separare chiaramente i *meccanismi* dalle *politiche* (*policies*)?
10. **Domanda a risposta aperta (Livello: Medio)**
    Quali sono i principali vantaggi e svantaggi di una struttura del sistema operativo basata sull'approccio a *microkernel*?

---

### **Capitolo 3: Processi**
11. **Domanda a risposta aperta (Livello: Medio)**
    Descrivete le azioni fondamentali intraprese dal kernel durante l'esecuzione di un cambio di contesto (*context switch*) tra due processi.
12. **Domanda a risposta multipla (Livello: Facile)**
    Quando un processo crea un nuovo processo figlio tramite la chiamata di sistema `fork()`, quale dei seguenti elementi dello stato è condiviso tra il processo padre e il processo figlio?
    - a) Lo stack
    - b) L'heap
    - c) I segmenti di memoria condivisa
13. **Domanda a risposta aperta (Livello: Difficile)**
    Confrontate i due modelli principali di comunicazione tra processi (IPC): *memoria condivisa* e *scambio di messaggi*. Quali sono i rispettivi punti di forza e di debolezza?
14. **Domanda a risposta aperta (Livello: Medio)**
    Alcuni sistemi di elaborazione dispongono di multipli set di registri hardware. Cosa succede durante un cambio di contesto se il contesto del processo successivo è già stato caricato in uno di questi set di registri? E se invece tutti i registri sono occupati?

---

### **Capitolo 4: Thread e concorrenza**
15. **Domanda a risposta aperta (Livello: Facile)**
    Quali risorse vengono allocate quando si crea un thread? In cosa differiscono da quelle utilizzate quando si crea un intero processo?
16. **Domanda a risposta aperta (Livello: Medio)**
    Quali sono le differenze chiave tra i thread a livello utente (*user threads*) e i thread a livello kernel (*kernel threads*)? In quali circostanze un approccio è preferibile all'altro?
17. **Domanda a risposta multipla (Livello: Facile)**
    Quali tra i seguenti componenti dello stato di un programma sono condivisi tra i vari thread appartenenti al medesimo processo?
    - a) Valori dei registri della CPU
    - b) Memoria Heap
    - c) Variabili globali
    - d) Stack locale
18. **Domanda a risposta aperta (Livello: Medio)**
    È possibile avere *concorrenza* senza avere *parallelismo*? Giustificate la risposta spiegando la distinzione tra i due concetti.

---

### **Capitolo 5: Scheduling della CPU**
19. **Domanda a risposta aperta (Livello: Facile)**
    Spiegate la differenza tra lo scheduling della CPU *con prelazione* (*preemptive*) e *senza prelazione* (*non-preemptive*).
20. **Domanda a risposta aperta (Livello: Medio)**
    Tra i programmi *I/O-bound* e i programmi *CPU-bound*, per quale tipologia è più probabile che si verifichi un cambio di contesto volontario e per quale uno involontario? Motivate la risposta.
21. **Domanda a risposta multipla (Livello: Facile)**
    Quale tra i seguenti algoritmi di scheduling della CPU può generare il fenomeno dell'attesa indefinita (*starvation*)?
    - a) First-Come, First-Served (FCFS)
    - b) Shortest-Job-First (SJF)
    - c) Round-Robin (RR)
    - d) Scheduling per priorità
22. **Domanda a risposta aperta (Livello: Difficile)**
    Spiegate le differenze tra l'ambito della contesa per la CPU ristretto al processo (*PCS - Process-Contention Scope*) e quello allargato al sistema (*SCS - System-Contention Scope*).

---

### **Capitolo 6: Strumenti di sincronizzazione**
23. **Domanda a risposta aperta (Livello: Facile)**
    Definite il problema della *sezione critica* ed elencate i tre requisiti fondamentali che ogni soluzione a tale problema deve soddisfare.
24. **Domanda a risposta aperta (Livello: Medio)**
    Chiarite perché non sia corretto disabilitare le interruzioni su un sistema monoprocessore per implementare primitive di sincronizzazione destinate ad applicazioni utente.
25. **Domanda a risposta aperta (Livello: Medio)**
    Spiegate perché la disabilitazione delle interruzioni non costituisce un metodo appropriato per garantire la sincronizzazione nei sistemi multiprocessore.

---

### **Capitolo 7: Esempi di sincronizzazione**
26. **Domanda a risposta aperta (Livello: Medio)**
    Spiegate perché i moderni sistemi operativi come Windows e Linux implementano molteplici meccanismi di locking (ad esempio spinlock, mutex, semafori, lock adattivi) anziché utilizzare un solo tipo di lock.
27. **Domanda a risposta aperta (Livello: Medio)**
    Descrivete come può verificarsi una situazione di stallo (*deadlock*) nel classico problema dei *filosofi a cena* (*dining philosophers*).

---

### **Capitolo 8: Stallo dei processi (Deadlock)**
28. **Domanda a risposta aperta (Livello: Medio)**
    Elencate e spiegate le quattro condizioni necessarie affinché si possa verificare una situazione di stallo (*deadlock*) in un sistema.
29. **Domanda a risposta aperta (Livello: Facile)**
    È possibile che una situazione di stallo (*deadlock*) coinvolga un solo processo dotato di un singolo thread? Argomentate la risposta.

---

### **Capitolo 9: Memoria centrale**
30. **Domanda a risposta aperta (Livello: Facile)**
    Spiegate la differenza tra la *frammentazione interna* e la *frammentazione esterna* nella gestione della memoria centrale.

---

🎯 Se vuoi, possiamo procedere insieme con la correzione di un gruppo di risposte o posso generare un quiz interattivo per testarti direttamente su uno di questi capitoli specifici.
