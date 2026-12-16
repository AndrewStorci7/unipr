##### capitolo 1:
1. i 3 scopi principali di un sistema operativo sono: milgiorare la gestione delle risorse, permettere all'utente neofita di comunicare con l'hardware, e la terza mi sfugge sempre
2. la difficolta' principale e' quella di permettere l'esecuzione di istruzioni o di processi in un determinato istante, dato che i sistemi real-time sono per esempio i sistemi installati sulle autovetture e sono quelli che permettono di attivare l'airbag in caso di incidente pericoloso, per questo il tempismo esatto conta.
3. a, d, e
4. lo scopo delle interruzioni e' quello di interrompere un processo per farne eseguire un'altro al suo posto. La differenza tra `trap` ed interruzione hardware e' che la `trap` viene lanciata dal processo (o meglio dal software), mentre un interruzione hardware direttamente dalle componenti.
5. Nastri magnetici, Disco Ottico, Dischi magnetici, SSD/NVM, RAM, Cache e registri della CPU.

##### capitolo 2:
6. le chiamate di `system call` non sono altro che chiamate all'API del sistema operativo che sono un interfaccia per le applicazioni utente per poter comunicare ed eseguire funzioni del sistema operativo (e che lavorano con l'hardware)
7. Lo scopo della `shell` e' quello fare un interfaccia a riga di comando (CLI) per l'utente per poter comunicare e chiamare `system call`. La `shell` viene separata dal kernel perche' in caso di errori o blocchi, sarebbe indipendente e non bloccherebbe tutto il sistema operativo, inoltre permette di essere personlizzata.
8. Non lo so
9. Perche' i meccanismi ne determinano il funzionamento, ovvero come funziona, mentre le politiche ne determinano il comportamento, ovvero cosa dovrebbero fare
10. I vantaggi di un microkernel e' che e' molto leggero e che quindi puo' essere installato su hardware con risorse molto ridotte e che in caso di crash di un driver non viene compromesso il kernel, lo svantaggio invece e' che c'e' una maggior possibilita' di overhead dato dal continuo scambio di messaggi tra processi

##### capitolo 3:
11. Lista delle azioni principali: 
    1. il kernel riceve un interrupt per il processo `p1`
    2. salva lo stato corrente del processo `p1`
    3. carica un processo dalla lista (`p2`)
    4. esegue il processo fino ad un'altra interruzione
    5. salva lo stato del processo `p2`
    6. carica lo stato del processo `p1`
    7. continua l'esecuzione del processo `p1`
12. c
13. Il modello a **memoria condivisa** permette di comunicare con piu' processi ma la sincronizzazione e la concorrenza degli accessi in memoria deve essere gestita dal programmatore, mentre per lo scambio di messaggi (tramite socket) e' il sistema operativo a gestirli e possono inviare grose quantita' di dati. 
14. Se un processo e' gia' stato caricato viene lanciata un'interrupt e uno dei due viene interrotto (di solito l'ultimo arrivato), mentre re tutti i registri sono pieni, viene inserito in una coda di attesa.

### Correzzione offerta da NotebookLM

Ecco la valutazione delle tue risposte per le domande dei primi tre capitoli, seguita dall'analisi dettagliata di ciascun errore o omissione nelle risposte insufficienti.

---

### 📊 Tabella Riassuntiva delle Valutazioni

| Capitolo | N. | Argomento Domanda | Voto | Esito |
| :--- | :---: | :--- | :---: | :---: |
| **Capitolo 1** | **1** | Scopi principali di un Sistema Operativo | **5.0 / 10** | ❌ Insufficiente |
| | **2** | Difficoltà nei sistemi Real-Time | **8.5 / 10** |  Sufficiente |
| | **3** | Istruzioni in modalità privilegiata (kernel) | **10 / 10** |  Eccellente |
| | **4** | Scopo degli interrupt e differenza con le trap | **6.0 / 10** |  Sufficiente |
| | **5** | Ordinamento gerarchia di memoria | **10 / 10** |  Eccellente |
| **Capitolo 2** | **6** | Scopo delle System Call | **8.5 / 10** |  Sufficiente |
| | **7** | Scopo e separazione della Shell dal kernel | **9.0 / 10** |  Ottimo |
| | **8** | Metodi di passaggio parametri nelle System Call | **0.0 / 10** | ❌ Non risposta |
| | **9** | Separazione tra Meccanismi e Politiche | **5.5 / 10** | ❌ Insufficiente |
| | **10** | Vantaggi e svantaggi della struttura Microkernel | **8.5 / 10** |  Sufficiente |
| **Capitolo 3** | **11** | Azioni del kernel durante un Context Switch | **6.5 / 10** |  Sufficiente |
| | **12** | Condivisione tra padre e figlio con `fork()` | **10 / 10** |  Eccellente |
| | **13** | Confronto IPC: Memoria Condivisa vs Scambio Messaggi | **6.0 / 10** |  Sufficiente |
| | **14** | Multipli set di registri hardware e Context Switch | **2.0 / 10** | ❌ Insufficiente |

**Media Complessiva:** **6.8 / 10** (*Pienamente sufficiente nel complesso*).

---

### ❌ Spiegazione Dettagliata delle Risposte Insufficienti (< 6/10)

#### **1. Domanda 1 (Voto: 5.0 / 10)**
* **Cosa mancava / Errore:** Hai individuato la gestione delle risorse e la funzione d'interfaccia/comodità per l'utente, ma ti è sfuggito il terzo scopo fondamentale della definizione classica.
* **Spiegazione dettagliata:** Secondo la trattazione teorica del manuale, i tre scopi principali di un sistema operativo sono:
  1. **Eseguire i programmi utente** e facilitare la risoluzione dei problemi dell'utente.
  2. **Rendere il sistema informatico comodo e pratico da usare** (*convenience*), agendo da intermediario tra l'utente e l'hardware.
  3. **Utilizzare l'hardware del computer in modo efficiente** (*efficiency*), allocando e coordinando le risorse di calcolo (CPU, memoria, I/O).

---

#### **2. Domanda 8 (Voto: 0.0 / 10)**
* **Cosa mancava / Errore:** Domanda lasciata in bianco ("Non lo so").
* **Spiegazione dettagliata:** I tre metodi generali utilizzati da un'applicazione utente per passare i parametri al kernel durante una chiamata di sistema (*system call*) sono:
  1. **Nei registri della CPU:** I parametri vengono scritti direttamente nei registri del processore. È il metodo più rapido, ma è limitato dal numero fisso di registri disponibili.
  2. **Tramite un blocco di memoria o tabella (*Block / Table*):** I parametri vengono salvati in un blocco di memoria contiguo e l'indirizzo di partenza di tale blocco viene passato come singolo parametro all'interno di un registro. Questo approccio è usato da sistemi come Linux e Solaris quando il numero di parametri è elevato.
  3. **Sullo stack di sistema:** Il programma applicativo inserisce (*push*) i parametri nello stack di memoria, da cui il sistema operativo li preleva (*pop*).

---

#### **3. Domanda 9 (Voto: 5.5 / 10)**
* **Cosa mancava / Errore:** Hai definito correttamente il significato di meccanismo ("come funziona") e politica ("cosa fare"), ma non hai risposto al quesito fondamentale, ovvero **perché** sia auspicabile separarli.
* **Spiegazione dettagliata:** La separazione tra meccanismi e politiche è un principio guida per garantire la **flessibilità e la modularità** del sistema operativo:
  * I **meccanismi** sono le strutture di basso livello che determinano *come* eseguire un'operazione (ad esempio le istruzioni hardware per effettuare un cambio di contesto o impostare un timer) e cambiano raramente nel tempo.
  * Le **politiche** stabiliscono *cosa* e *quando* debba essere fatto (ad esempio quale processo scegliere e per quanto tempo assegnargli la CPU) e variano spesso a seconda dell'ambiente operativo o delle esigenze utente.
  
  **Il vantaggio principale:** separando i due concetti, è possibile modificare o riprogrammare le politiche senza dover riscrivere o alterare i meccanismi sottostanti, rendendo il sistema facilmente adattabile a contesti diversi.

---

#### **4. Domanda 14 (Voto: 2.0 / 10)**
* **Cosa mancava / Errore:** C'è stato un fraintendimento architetturale. Hai descritto l'interruzione di processi e le code di attesa, mentre la domanda si riferiva alla gestione fisica dei **registri della CPU**.
* **Spiegazione dettagliata:** Nelle architetture che dispongono di multipli set di registri hardware:
  1. **Se il contesto del processo successivo è già presente in uno dei set di registri:** Il cambio di contesto non richiede il salvataggio/caricamento di dati in RAM; il sistema operativo deve semplicemente **modificare un puntatore** al set di registri corrente. L'operazione diventa quasi istantanea.
  2. **Se tutti i set di registri sono occupati:** Il sistema operativo deve liberare uno dei set salvandone il contenuto nella memoria RAM (all'interno del PCB del relativo processo) e caricare poi il contesto del nuovo processo dalla RAM al set di registri reso disponibile.

---

###  Feedback e Suggerimenti sulle Risposte Sufficienti (>= 6/10)

* **Domanda 2 (8.5/10):** Ottima l'esemplificazione dell'airbag. Per completarla al meglio, ricorda di citare espressamente il concetto di **deadline** (scadenza temporale tassativa) e di **determinesimo** della latenza di interrupt e dispatch.
* **Domande 3 e 5 (10/10):** Perfette, risposte esatte senza alcuna sbavatura.
* **Domanda 4 (6.0/10):** Hai centrato la distinzione tra causa software (trap) e hardware (interrupt). Tuttavia, la definizione dello scopo dell'interrupt era riduttiva: lo scopo primario è **segnalare alla CPU eventi asincroni o richieste di servizio** evitando il *polling* continuativo, non solo effettuare il cambio di contesto.
* **Domande 6 e 7 (8.5/10 e 9/10):** Molto chiare ed esaustive sui concetti di interfaccia utente/kernel e isolamento dai crash.
* **Domanda 10 (8.5/10):** Corretta l'analisi dell'affidabilità e dell'overhead dato dal passaggio di messaggi IPC.
* **Domanda 11 (6.5/10):** La sequenza logica è corretta, ma assicurati di citare sempre il **Process Control Block (PCB)** come la struttura dati in cui lo stato viene salvato e ripristinato.
* **Domanda 12 (10/10):** Esatto, i segmenti di memoria condivisa sono l'unica componente condivisa.
* **Domanda 13 (6.0/10):** Hai indicato correttamente la gestione della sincronizzazione. Fai attenzione però ad un dettaglio: la **memoria condivisa è la più veloce** e adatta per grandi volumi di dati (poiché non richiede l'intervento del kernel dopo l'inizializzazione), mentre lo scambio di messaggi soffre di overhead per volumi elevati a causa delle continue system call e copie dei dati.