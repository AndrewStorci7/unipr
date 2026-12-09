# Strumenti per la sincronizzazione

### 1. Variabili Atomiche (*Atomic Variables*)
* **Cosa sono:** Si basano su istruzioni hardware indivisibili (come `compare_and_swap` o `test_and_set`) e consentono operazioni di lettura-modifica-scrittura garantite come atomiche senza interruzioni.
* **A cosa servono:** Sono ideali e molto leggere per aggiornare una **singola variabile di tipo base** (interi o booleani), come un contatore condiviso o un generatore di sequenze, senza dover ricorrere a lock pesanti.
* **Differenza e limiti:** Non possono proteggere regioni di codice estese o strutture dati composte. Ad esempio, rendere atomico l'incremento di un contatore non impedisce a due consumatori di valutare simultaneamente una condizione complessa e generare una race condition sul buffer.

---

### 2. Lock Mutex (*Mutual Exclusion Locks*)
* **Cosa sono:** Sono lo strumento software più semplice fornito dal sistema operativo per proteggere una sezione critica.
* **Come funzionano:** Operano come una variabile booleana dotata di due sole operazioni atomiche: `acquire()` per prendere possesso del lock prima di entrare nella sezione critica, e `release()` per rilasciarlo all'uscita. Se implementati con attesa attiva vengono detti *spinlock*, mentre nelle API complete (come i lock POSIX o Windows) sospendono il thread mettendolo in una coda d'attesa.
* **Perché non sono sempre "i più efficaci":** Sono eccellenti e leggeri per la mutua esclusione binaria (un solo thread alla volta). Tuttavia, la sospensione e il risveglio di un thread comportano l'overhead del cambio di contesto. Inoltre, un mutex gestisce solo l'accesso esclusivo: non regola la condivisione di insiemi con più risorse disponibili né gestisce attese logiche complesse.

---

### 3. Semafori (*Semaphores*)
* **Cosa sono:** Strumenti di sincronizzazione più flessibili basati su una variabile intera \\(S\\), manipolabile unicamente da due operazioni atomiche: `wait()` (o `P()`) e `signal()` (o `V()`).
* **Le due varianti principali:**
  * **Semafori binari:** Il valore può essere solo \\(0\\) o \\(1\\), funzionando di fatto in modo analogo ai lock mutex.
  * **Semafori contatore (*counting semaphores*):** Il valore può spaziare su un dominio intero non ristretto ed è inizializzato al numero di unità di una data risorsa disponibile. Ogni `wait()` decrementa il contatore; quando raggiunge lo zero, i processi successivi si bloccano finché altri non rilasciano le risorse tramite `signal()`.
* **Problema:** L'uso dei semafori è interamente a carico del programmatore: l'inversione accidentale di chiamate (es. chiamare `signal` prima di `wait`) o l'omissione di una di esse causa violazioni della mutua esclusione o situazioni di deadlock.

---

### 4. Monitor
* **Cosa sono:** Un **costrutto ad alto livello** (un tipo di dato astratto/classe) fornito direttamente da alcuni linguaggi di programmazione (come Java o C#) per risolvere gli errori intrinseci dei semafori.
* **Come funzionano:** Il monitor incapsula dati condivisi e procedure. La sua proprietà chiave è che **un solo processo o thread alla volta può essere attivo all'interno del monitor**. La mutua esclusione è garantita automaticamente a livello di linguaggio/runtime: il programmatore non deve scrivere manualmente `acquire/release` o `wait/signal` per accedere ai dati condivisi.

---

### 5. Variabili di Condizione (*Condition Variables*)
* **Cosa sono e a cosa servono:** Non modificano un dato atomico e **non servono a garantire la mutua esclusione da sole**. Servono per la **cooperazione e la sincronizzazione di stato**: consentono a un thread di sospendersi in attesa che si verifichi una specifica condizione logica (es. "il buffer contiene almeno un elemento"), rilasciando temporaneamente l'accesso esclusivo per far lavorare altri thread.
* **Operazioni:**
  * `wait()`: sospende il thread chiamante e rilascia il lock/monitor.
  * `signal()`: risveglia un thread che era in attesa su quella condizione. Se nessun thread è in attesa, l'operazione non ha effetto alcuno (a differenza del semaforo, dove `signal()` incrementa sempre il valore dello stato).
* **Dove si trovano:**
  * All'interno dei **monitor**, per gestire le attese su specifiche condizioni logiche.
  * Nelle librerie come **POSIX Pthreads** o **Java**, dove vengono associate esplicitamente a un lock mutex (`pthread_mutex_t` con `pthread_cond_t`, oppure `ReentrantLock` con `Condition`) per coordinare l'attesa.

---

### Quadro comparativo riassuntivo

| Strumento | Livello di astrazione | Scopo principale | Come gestisce la mutua esclusione |
| :--- | :--- | :--- | :--- |
| **Variabile atomica** | Basso / Hardware | Aggiornare un singolo valore base (es. contatore) | Tramite istruzioni indivisibili (es. CAS) senza lock di blocco |
| **Lock Mutex** | Medio / Software | Proteggere una generica sezione critica per 1 solo thread | `acquire()` / `release()` (blocco o spinlock) |
| **Semaforo contatore** | Medio / OS | Regolare l'accesso a un pool di \\(N\\) risorse o sincronizzare eventi | Tramite contatore intero e operazioni atomiche `wait()` / `signal()` |
| **Monitor** | Alto / Linguaggio | Struttura sicura che incapsula codice e dati condivisi | Automatica: il linguaggio ammette un solo thread alla volta nel monitor |
| **Condition Variable** | Complementare (in monitor o con mutex) | Mettersi in attesa o segnalare il verificarsi di una condizione logica | Non garantisce la mutua esclusione; rilascia il lock durante l'attesa e lo riacquisisce al risveglio |