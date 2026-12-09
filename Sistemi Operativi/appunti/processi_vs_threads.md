Per chiarire la differenza tra processi e thread e capire quando utilizzare l'uno o l'altro, analizziamo nel dettaglio la struttura della memoria, la questione della concorrenza e i criteri di scelta progettuale.

1. Differenza tra Processo e Thread e condivisione della memoria

La tua intuizione sulla memoria è corretta:

Processo: è un'unità di lavoro pesante (heavyweight) che rappresenta un programma in esecuzione con un proprio spazio di indirizzamento isolato e protetto. Include le sezioni di testo/codice, dati (variabili globali), heap e stack. Poiché i processi risiedono in spazi di memoria distinti, per cooperare e scambiarsi informazioni devono ricorrere esplicitamente a meccanismi di comunicazione interprocesso (IPC), come la memoria condivisa (shared memory) o lo scambio di messaggi (message passing, code, pipe).

Thread: è l'unità di base di utilizzo della CPU (detto anche processo leggero o lightweight). I thread non possiedono uno spazio di memoria isolato: appartengono a un processo genitore e condividono per default il codice, la sezione dati (variabili globali), l'heap e le risorse del sistema operativo (come i file aperti) con tutti gli altri thread dello stesso processo. Ogni thread mantiene in modo privato unicamente il proprio identificatore (ID), il Program Counter (PC), l'insieme dei registri e il proprio stack per gestire le chiamate di funzione locali (oltre all'eventuale Thread-Local Storage per dati privati statici).

2. Chiarimento sulla Concorrenza: processi vs thread

La supposizione che i processi non possano essere eseguiti concorrentemente è un falso mito:

Sia i processi sia i thread possono essere eseguiti in modo concorrente e in parallelo.

La concorrenza si ha quando più attività compiono progressi nel tempo, ad esempio mediante il multiplexing/time-sharing della CPU operato dallo scheduler, che alterna l'esecuzione di processi diversi anche su un singolo processore.

Il parallelismo fisico si realizza quando due o più flussi di istruzioni vengono eseguiti simultaneamente su CPU o core distinti.

I sistemi operativi sono nati eseguendo più processi concorrenti (multiprogrammazione e multitasking); la nascita dei thread ha permesso di portare la concorrenza e il parallelismo all'interno di una singola applicazione.

3. Quando conviene usare i Thread?

I thread sono la scelta ideale quando diverse sotto-attività devono cooperare strettamente o quando si desidera massimizzare le prestazioni all'interno di una stessa applicazione:

Reattività (Responsiveness): se una parte di un'applicazione è impegnata in un'operazione lenta o bloccante (come I/O su disco o chiamate di rete), un thread separato può occuparsene mentre un altro thread mantiene attiva e reattiva l'interfaccia utente.

Economia e Basso Overhead: creare un thread richiede molto meno tempo e memoria rispetto alla creazione di un nuovo processo (tramite fork), e anche il cambio di contesto (context switch) tra thread dello stesso processo è molto più rapido poiché non richiede la commutazione delle tabelle delle pagine di memoria.

Condivisione efficiente dei dati: i thread leggono e scrivono sulle stesse strutture dati e variabili globali alla velocità della memoria, senza il sovraccarico di canali IPC complessi.

Scalabilità su architetture multicore: consentono di distribuire agevolmente compiti o porzioni di dati su diversi core (ad esempio calcoli matriciali, server multithread per servire richieste di rete).

4. Quando conviene usare i Processi?

Nonostante i vantaggi dei thread, i processi separati rimangono preferibili o indispensabili in diversi scenari:

Isolamento dei guasti e Tolleranza agli errori: se un thread commette un errore critico (es. puntatore errato, segmentation fault, eccezione non gestita), l'intero processo e tutti i suoi thread terminano all'istante. Con processi separati, invece, il crash di uno non impatta la stabilità degli altri.

Esempio tipico: i browser moderni (come Google Chrome) utilizzano un'architettura multiprocesso in cui ogni scheda/sito web gira in un processo separato; in questo modo, se una pagina web va in blocco o crash, solo quel processo di rendering si chiude senza far cadere il browser.

Sicurezza e Sandbox: i processi consentono di confinare il codice non fidato in ambienti isolati con privilegi ridotti (sandboxing), impedendo l'accesso non autorizzato ai file o alla memoria di altre componenti dell'applicazione.

Evitare problemi di sincronizzazione complessi: la memoria condivisa automatica dei thread espone al rischio costante di race condition e richiede meccanismi di sincronizzazione (mutex, semafori, monitor) complessi e soggetti a deadlock. Se le attività sono naturalmente indipendenti e comunicano solo tramite messaggi ben definiti, i processi evitano alla radice la corruzione accidentale della memoria.

💡 Possiamo approfondire uno dei problemi classici di sincronizzazione tra thread (come il problema del buffer limitato o dei lettori-scrittori) per vedere concretamente come evitare le race condition sui dati condivisi.
