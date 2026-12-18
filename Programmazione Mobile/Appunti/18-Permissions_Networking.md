# Lezione 18 
### Slide 1 – Permessi e Networking (Permissions & Networking)

**1. Traduzione**
**Permessi e Networking**  
Ing. Gianfranco Lombardo, Ph.D.  
gianfranco.lombardo@unipr.it

**2. Spiegazione del professore**
Questa è la slide introduttiva del modulo dedicato alla sicurezza dei dati e alla comunicazione di rete nelle applicazioni Android. In questo capitolo colleghiamo il concetto di sicurezza e isolamento (sandboxing) alla necessità dell'app di comunicare con server remoti per recuperare o inviare dati dinamici tramite chiamate HTTP/HTTPS.

**3. Esempio pratico**
Trattandosi della slide del titolo, prepariamo la struttura di base per modellare lo stato di una chiamata di rete in Kotlin moderno con Jetpack Compose:

```kotlin
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.setValue
import androidx.lifecycle.ViewModel

// Sealed interface per rappresentare i tre possibili stati della rete nella UI
sealed interface NetworkUiState {
    object Loading : NetworkUiState
    data class Success(val responseText: String) : NetworkUiState
    data class Error(val message: String) : NetworkUiState
}

class MainViewModel : ViewModel() {
    var uiState: NetworkUiState by mutableStateOf(NetworkUiState.Loading)
        private set
}
```

**4. Dal mondo reale**
Nello sviluppo aziendale, l'integrazione tra sicurezza (permessi) e networking è fondamentale: quasi tutte le app in produzione consumano REST APIs (Representational State Transfer Application Programming Interfaces). Capire le regole di sicurezza evita problemi di vulnerabilità e rigetti in fase di review sul Google Play Store.

**5. Collegamenti**
* **Lezione 10 – Introduzione ad Android**: L'architettura a livelli dello stack Android (Linux Kernel, Java API Framework).
* **Lezione 16 – Architettura delle App**: La separazione tra UI, ViewModel e livello dati (Repository).

**6. Da ricordare per l'esame**
* **La Lezione 18 tratta l'interazione tra il modello di sicurezza dei permessi Android e la comunicazione HTTP con i Web Service**.
* **Il modello di sicurezza impone che ogni risorsa esterna alla sandbox sia protetta da permessi dichiarati esplicitamente**.

**Domanda di verifica:**
*Quali sono i due grandi argomenti trattati in questa lezione e qual è il loro legame concettuale?*

Risposta:
*I permessi e il networking. Il legame è la sicurezza: la comunicazione di rete (Internet) esce dai confini della sandbox dell'applicazione e richiede pertanto un'autorizzazione formale gestita dal sistema operativo.*

---

### Slide 2 – Permessi in Android (Android permissions)

**1. Traduzione**
**Permessi in Android**
* **Ogni app viene eseguita in un sandbox (ambiente isolato).** Android separa ciascuna app dalle altre e dai componenti del dispositivo: per impostazione predefinita un'app non può leggere i contatti, usare la fotocamera o persino aprire una connessione di rete.
* **Un permesso apre una porta.** Per accedere a dati sensibili dell'utente (contatti, SMS, posizione) o funzionalità di sistema (fotocamera, microfono, Internet), l'app deve possedere il permesso corrispondente.
* **Perché:** per proteggere la privacy dell'utente e le altre app. L'utente, e non lo sviluppatore, ha l'ultima parola sui dati sensibili.

**2. Spiegazione del professore**
In Android vige il principio del minimo privilegio (*Principle of Least Privilege*). Ogni applicazione installata riceve un UID (User Identifier, identificatore utente Linux) univoco. Il sistema operativo crea un confine invisibile — la sandbox — attorno ai processi e ai file dell'app. Nessuna app può spiare i file di un'altra app né accedere all'hardware a meno che non chieda un permesso formale. Il proprietario dei dati è l'utente finale: i permessi servono a restituire il controllo completo all'utente.

**3. Esempio pratico**
Verifica della disponibilità di un permesso in Kotlin prima di effettuare qualsiasi operazione protetta:

```kotlin
import android.content.Context
import android.content.pm.PackageManager
import androidx.core.content.ContextCompat

// Funzione helper per verificare se un permesso è già stato concesso dal sistema
fun isPermissionGranted(context: Context, permission: String): Boolean {
    return ContextCompat.checkSelfPermission(
        context,
        permission
    ) == PackageManager.PERMISSION_GRANTED
}
```

**4. Dal mondo reale**
Se si tenta di accedere a una risorsa hardware o dati sensibili senza il permesso necessario, il sistema operativo solleverà immediatamente una `java.lang.SecurityException`, provocando il crash dell'applicazione.

**5. Collegamenti**
* **Lezione 10 – Sandboxing e UID Linux**: Il sandbox di Android si basa direttamente sui meccanismi di isolamento del kernel Linux.
* **Lezione 20 – Sensori e Posizione**: La gestione dei permessi per i sensori hardware (come il GPS con `ACCESS_FINE_LOCATION`) segue questi principi di protezione.

**6. Da ricordare per l'esame**
* **Ogni applicazione Android è isolata all'interno del proprio sandbox basato su UID Linux**.
* **I permessi servono ad aprire porte specifiche del sandbox per accedere ad hardware o dati sensibili dell'utente**.
* **L'utente ha sempre l'ultima parola sulla concessione dei permessi**.

**Domanda di verifica:**
*Cos'è il sandbox in Android e qual è il suo scopo principale?*

Risposta:
*È un ambiente di isolamento basato sul modello di sicurezza di Linux (con UID dedicato) che impedisce a un'applicazione di accedere ai dati di altre app o alle risorse hardware del dispositivo senza autorizzazione.*

---

### Slide 3 – Dichiarazione dei permessi (Android permissions)

**1. Traduzione**
**Permessi in Android**
* **Il primo passo è sempre lo stesso:** dichiarare ogni permesso di cui l'app potrebbe aver bisogno tramite il tag `<uses-permission>` nel file `AndroidManifest.xml`, all'esterno del tag `<application>`.

**In `app/src/main/AndroidManifest.xml`:**
```xml
<manifest xmlns:android="http://schemas.android.com/apk/res/android">
    <uses-permission
        android:name="android.permission.INTERNET" />
    <uses-permission
        android:name="android.permission.USE_BIOMETRIC" />
    <application …>
        <activity android:name=".MainActivity" …>
        </activity>
    </application>
</manifest>
```

**2. Spiegazione del professore**
Il file `AndroidManifest.xml` rappresenta il contratto dichiarativo dell'applicazione con il sistema operativo Android. Prima che l'app venga eseguita, il Package Manager legge questo file per conoscere i componenti dell'app e quali permessi richiede.
Regola sintattica fondamentale: i tag `<uses-permission>` vanno posizionati come figli diretti del tag radice `<manifest>`, **mai** all'interno del tag `<application>`!

**3. Esempio pratico**
Struttura corretta di un file `AndroidManifest.xml` con la dichiarazione dei permessi:

```xml
<?xml version="1.0" encoding="utf-8"?>
<manifest xmlns:android="http://schemas.android.com/apk/res/android"
    package="com.example.myapp">

    <!-- Permessi dichiarati all'esterno del tag <application> -->
    <uses-permission android:name="android.permission.INTERNET" />
    <uses-permission android:name="android.permission.USE_BIOMETRIC" />

    <application
        android:allowBackup="true"
        android:label="@string/app_name"
        android:theme="@style/Theme.MyApp">
        
        <activity
            android:name=".MainActivity"
            android:exported="true">
            <intent-filter>
                <action android:name="android.intent.action.MAIN" />
                <category android:name="android.intent.category.LAUNCHER" />
            </intent-filter>
        </activity>
    </application>
</manifest>
```

**4. Dal mondo reale**
Se dimentichi di inserire il tag `<uses-permission>` nel Manifest, le API di runtime (come la richiesta dei permessi pericolosi) non mostreranno il pop-up all'utente, restituendo subito l'esito di rifiuto.

**5. Collegamenti**
* **Lezione 10 – Il Manifest come contratto dichiarativo**: Dichiarazione dei permessi e componenti per l'Intent Resolution.
* **Lezione 19 – Background & WorkManager**: La dichiarazione dei permessi per i Foreground Service deve risiedere anch'essa nel Manifest.

**6. Da ricordare per l'esame**
* **Il primo passo obbligatorio per qualsiasi permesso è la sua dichiarazione nel file `AndroidManifest.xml`**.
* **Il tag `<uses-permission>` deve essere posizionato sempre all'esterno del tag `<application>` e all'interno del tag `<manifest>`**.

**Domanda di verifica:**
*Dove deve essere posizionato il tag `<uses-permission>` all'interno del file AndroidManifest.xml?*

Risposta:
*All'esterno del tag `<application>`, direttamente sotto il tag radice `<manifest>`.*

---

### Slide 4 – Livelli di protezione dei permessi (Three protection levels, based on the risk for the user)

**1. Traduzione**
**Tre livelli di protezione, basati sul rischio per l'utente**

* **Normal (Normale):** Accesso a risorse esterne al sandbox con pochissimo rischio per la privacy dell'utente o per le altre app. Concessi automaticamente al momento dell'installazione (*install time*). L'utente non viene interpellato e non può revocarli.
* **Signature (Firma):** Definiti da un'app e utilizzabili solo da app firmate con lo stesso certificato digitale. Esempio: le app dello stesso sviluppatore cooperano, mentre le app di terze parti restano escluse. Concessi al momento dell'installazione.
* **Dangerous (Pericoloso):** Dati privati dell'utente o funzionalità che potrebbero influenzare i dati archiviati o altre app. Concessi **a runtime (durante l'esecuzione):** l'app deve chiederli e l'utente può negarli o revocarli in seguito.

| Livello (*Level*) | Concesso quando? (*Granted when?*) | L'utente viene interpellato? (*User prompted?*) | Esempi (*Examples*) |
| :--- | :--- | :--- | :--- |
| **Normal** | Momento dell'installazione (*Install time*) | No | `INTERNET`, `ACCESS_NETWORK_STATE`, `VIBRATE` |
| **Signature** | Momento dell'installazione (*Install time*) | No | Permessi definiti dalle tue stesse app |
| **Dangerous** | Tempo di esecuzione (*Runtime*) | Sì | `CAMERA`, `ACCESS_FINE_LOCATION`, `READ_CONTACTS` |

**2. Spiegazione del professore**
Android suddivide i permessi in tre macro-categorie in base al livello di rischio per la riservatezza:
1. **Normal**: Permessi che non mettono a rischio la privacy dell'utente (es. vibrazione, accesso a Internet). Il sistema li concede automaticamente all'installazione.
2. **Signature**: Servono per far comunicare in modo sicuro due app distinte ma realizzate dallo stesso sviluppatore (che usano la stessa chiave di firma APK).
3. **Dangerous**: Permessi relativi a dati personali altamente sensibili (posizione GPS, fotocamera, contatti, microfono). Introdotti con Android 6.0, richiedono che l'app mostri una finestra di dialogo all'utente mentre l'app è in uso (*runtime prompt*). L'utente può negarli o revocarli in seguito dalle impostazioni del sistema operativo.

**3. Esempio pratico**
➕ Approfondimento: Differenza tra verifica di permessi Normal e Dangerous in Kotlin:

```kotlin
import android.Manifest
import android.content.Context
import android.content.pm.PackageManager
import androidx.core.content.ContextCompat

fun verifyPermissions(context: Context) {
    // 1. Permesso Normal (es. INTERNET) -> Concesso all'installazione, basta il Manifest!
    
    // 2. Permesso Dangerous (es. CAMERA) -> Da verificare e richiedere a runtime!
    val cameraGranted = ContextCompat.checkSelfPermission(
        context,
        Manifest.permission.CAMERA
    ) == PackageManager.PERMISSION_GRANTED

    if (cameraGranted) {
        // Possiamo procedere con l'uso della fotocamera
    } else {
        // Occorre lanciare la richiesta del permesso all'utente
    }
}
```

**4. Dal mondo reale**
È buona norma di progettazione dell'esperienza utente (UX Best Practice) richiedere i permessi *Dangerous* nel momento esatto in cui l'utente clicca sulla funzionalità che ne ha bisogno (*In-context permission request*), spiegando chiaramente il motivo della richiesta.

**5. Collegamenti**
* **Lezione 18 – Slide 5**: I permessi di rete (`INTERNET`) rientrano nella categoria dei permessi *Normal*.
* **Lezione 20 – Sensori e Posizione**: Gestione dei permessi *Dangerous* con Jetpack Compose (`rememberLauncherForActivityResult`) per accedere a GPS e contapassi.

**6. Da ricordare per l'esame**
* **I permessi Normal sono concessi automaticamente al momento dell'installazione**.
* **I permessi Signature richiedono che le app condividano il medesimo certificato di firma**.
* **I permessi Dangerous proteggono dati sensibili e devono essere richiesti e concessi obbligatoriamente a runtime**.

**Domanda di verifica:**
*Quali sono i tre livelli di protezione dei permessi in Android e in che momento viene concesso ciascun livello?*

Risposta:
*1. Normal: concesso all'installazione (Install time).*
*2. Signature: concesso all'installazione (Install time) solo se le app condividono la stessa firma.*
*3. Dangerous: concesso durante l'esecuzione dell'app (Runtime) mediante richiesta esplicita all'utente.*

---

### Slide 5 – Permessi di accesso a Internet (Internet access permissions)

**1. Traduzione**
**Permessi di accesso a Internet**
* Se la tua app deve eseguire operazioni di rete (ad es. per scaricare contenuti), devi dichiarare questi permessi nel tuo file `AndroidManifest.xml`.
* I permessi relativi a Internet fanno parte del livello *normal* (normale), quindi aggiungere le righe sopra al nostro file manifest è tutto ciò che devi fare. I permessi pericolosi (*dangerous permissions*), d'altra parte, richiedono più lavoro.

**In `AndroidManifest.xml`:**
```xml
<uses-permission android:name="android.permission.INTERNET" />
<uses-permission android:name="android.permission.ACCESS_NETWORK_STATE" />
```

**2. Spiegazione del professore**
La comunicazione verso l'esterno richiede l'apertura dei socket di rete. 
`android.permission.INTERNET` abilita l'apertura dei socket ed il traffico verso server HTTP/HTTPS.
`android.permission.ACCESS_NETWORK_STATE` permette di verificare se il dispositivo è connesso alla rete (Wi-Fi o Dati mobili).
Essendo permessi di livello **Normal**, il sistema operativo li concede all'installazione: la dichiarazione nel Manifest è l'unico requisito richiesto.

**3. Esempio pratico**
Estratto del file `AndroidManifest.xml` con i due permessi di rete:

```xml
<manifest xmlns:android="http://schemas.android.com/apk/res/android">

    <!-- Permessi di rete (Livello Normal) -->
    <uses-permission android:name="android.permission.INTERNET" />
    <uses-permission android:name="android.permission.ACCESS_NETWORK_STATE" />

    <application
        android:allowBackup="true"
        android:label="@string/app_name">
        <activity
            android:name=".MainActivity"
            android:exported="true">
            <intent-filter>
                <action android:name="android.intent.action.MAIN" />
                <category android:name="android.intent.category.LAUNCHER" />
            </intent-filter>
        </activity>
    </application>
</manifest>
```

**4. Dal mondo reale**
Da Android 9 (API 28), il sistema operativo blocca di default il traffico HTTP in chiaro (*Cleartext traffic*). Se colleghi l'app al tuo server locale su PC senza HTTPS, l'app andrà in errore con `CLEARTEXT communication not permitted`. Durante lo sviluppo locale si abilita `android:usesCleartextTraffic="true"` all'interno del tag `<application>`.

**5. Collegamenti**
* **Lezione 14 – Asynchronous Programming & Coroutines**: Le chiamate di I/O autorizzate da `INTERNET` devono essere eseguite fuori dal Main Thread (usando `withContext(Dispatchers.IO)`) per evitare dialoghi di ANR.
* **Lezione 16 – Architettura delle App & Retrofit**: Il permesso `INTERNET` consente alle librerie di networking (come Retrofit) di effettuare le chiamate di rete configurate nel Repository.

**6. Da ricordare per l'esame**
* **I permessi `INTERNET` e `ACCESS_NETWORK_STATE` appartengono al livello *Normal* e vengono concessi automaticamente all'installazione dell'app**.
* **Dichiarare i permessi nel Manifest è necessario, ma le chiamate di rete richiedono comunque l'esecuzione su un thread di background**.

**Domanda di verifica:**
*Perché per il permesso `INTERNET` non occorre mostrare un pop-up di richiesta all'utente a runtime?*

Risposta:
*Perché appartiene alla categoria dei permessi Normal, che comportano un rischio limitato per la privacy dell'utente e vengono concessi automaticamente dal sistema al momento dell'installazione.*

### Slide 6 – Buone pratiche sui permessi delle app (Best practices on app permissions)

**1. Traduzione**
**Buone pratiche sui permessi delle app**  
Ecco alcune buone pratiche quando si lavora con i permessi delle app:
* **Utilizza solo i permessi necessari per il funzionamento della tua app.** In base a come stai usando i permessi, potrebbe esserci un altro modo per fare ciò che ti serve (intent di sistema, identificatori, gestione in background delle chiamate) senza fare affidamento sull'accesso a informazioni sensibili.
* **Presta attenzione ai permessi richiesti dalle librerie.** Quando includi una libreria, erediti anche i suoi requisiti di permesso. Dovresti essere consapevole di cosa stai includendo, dei permessi che richiede e di quale sia il loro scopo.
* **Sii trasparente.** Quando fai una richiesta di permesso, sii chiaro su cosa stai accedendo e perché, in modo che gli utenti possano prendere decisioni informate. Rendi queste informazioni disponibili insieme alla richiesta di permesso, inclusi i dialoghi di installazione, esecuzione o aggiornamento.

---

**2. Spiegazione del professore**
Richiedere troppi permessi o chiederli al momento sbagliato mina la fiducia dell'utente. Il principio cardine è ridurre al minimo le richieste di permessi *Dangerous* (pericolosi).

Spesso gli sviluppatori junior chiedono un permesso pericoloso quando basterebbe un **Implicit Intent** (Intent implicito): ad esempio, se la tua app deve far scattare una foto all'utente, non serve chiedere il permesso `CAMERA` e gestire la fotocamera a basso livello; basta lanciare un Intent verso l'app Fotocamera di sistema, la quale scatterà la foto e restituirà l'immagine all'app.

Un altro aspetto fondamentale riguarda le librerie di terze parti (es. SDK di analisi o annunci): quando aggiungi una dipendenza nel `build.gradle.kts`, il *Manifest Merger* di Gradle unisce automaticamente i permessi dichiarati dalla libreria nel tuo `AndroidManifest.xml` finale. Controllare sempre il Manifest generato evita spiacevoli sorprese in produzione.

---

**3. Esempio pratico**
Anziché richiedere il permesso `CAMERA` a runtime, usiamo un Intent implicito con il contratto `TakePicturePreview` di Jetpack Compose per catturare un'immagine senza gestire permessi rischiosi:

```kotlin
import android.graphics.Bitmap
import androidx.activity.compose.rememberLauncherForActivityResult
import androidx.activity.result.contract.ActivityResultContracts
import androidx.compose.material3.Button
import androidx.compose.material3.Text
import androidx.compose.runtime.Composable
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.remember
import androidx.compose.runtime.setValue

@Composable
fun CameraWithoutPermissionDemo() {
    var capturedImage by remember { mutableStateOf<Bitmap?>(null) }

    // Il contratto TakePicturePreview delega lo scatto all'app Fotocamera di sistema
    val launcher = rememberLauncherForActivityResult(
        contract = ActivityResultContracts.TakePicturePreview()
    ) { bitmap: Bitmap? ->
        capturedImage = bitmap
    }

    Button(onClick = { launcher.launch(null) }) {
        Text("Scatta foto (senza permesso CAMERA)")
    }
}
```

---

**4. Dal mondo reale**
* **Rigetto dallo store**: Google Play Store analizza i permessi richiesti dall'APK. Se richiedi permessi sensibili (come `READ_SMS` o `READ_CALL_LOG`) senza una giustificazione valida e core rispetto alle funzionalità dell'app, l'aggiornamento viene rifiutato automaticamente.
* **Fuga di utenti al primo avvio**: Chiedere 5 permessi pericolosi di seguito non appena l'app viene aperta porta a un tasso di disinstallazione elevatissimo. I permessi vanno chiesti *in-context*, nel momento esatto in cui l'utente tocca il pulsante della funzionalità.

---

**5. Collegamenti**
* **Lezione 10 – Intents ed Intent Filters**: L'uso degli Intent impliciti consente di delegare operazioni sensibili (scattare una foto, selezionare un contatto) ad app esterne anziché richiedere permessi diretti.
* **Lezione 20 – Sensori e Posizione**: Applicazione pratica delle linee guida di trasparenza spiegando all'utente la motivazione prima di lanciare la richiesta del permesso `ACCESS_FINE_LOCATION`.

---

**6. Da ricordare per l'esame**
* **I permessi richiesti dalle librerie di terze parti vengono ereditati automaticamente dall'app tramite il Manifest Merger**.
* **È preferibile delegare le azioni sensibili agli Intent di sistema anziché richiedere permessi pericolosi gratuiti**.
* **La richiesta dei permessi deve essere trasparente e spiegata chiaramente all'utente (principio di trasparenza e minimo privilegio)**.

**Domanda di verifica:**
*Perché l'inclusione di una libreria esterna nel progetto può rappresentare un rischio legato ai permessi?*

Risposta:
*Perché in fase di build il Manifest Merger di Gradle unisce il manifest della libreria a quello dell'applicazione, ereditando automaticamente tutte le richieste di permessi dichiarati dalla libreria stessa.*

---

### Slide 7 – Accesso trasparente e introduzione ai Web Service HTTP (Make system accesses explicit & HTTP and Webservice)

**1. Traduzione**
**Rendere espliciti gli accessi di sistema**
* **Fornisci indicazioni continue quando accedi a funzionalità sensibili** (ad esempio, la fotocamera o il microfono). Chiarire agli utenti quando stai raccogliendo dati evita la percezione che tu stia raccogliendo informazioni in modo furtivo.

**HTTP e Web Service**
**Perché le app comunicano con i server:**
* **Contenuti freschi** che cambiano ogni giorno, senza aggiornare l'app.
* **Dati condivisi** tra gli utenti: funzionalità social, messaggi.
* **Calcoli pesanti** delegati a server potenti, come un LLM (Large Language Model).
* **Archiviazione** oltre ciò che il dispositivo può contenere.

**Perché usare una libreria:**
* Android possiede classi di rete a basso livello, ma una richiesta necessita di connessioni, thread, timeout, codifica e parsing.
* Una libreria come **Retrofit** gestisce questi dettagli in modo efficiente e robusto, così scriviamo solo ciò che è specifico per la nostra app.

---

**2. Spiegazione del professore**
La slide introduce la seconda parte della lezione: il **Networking**. Le applicazioni mobile moderne sono raramente isolate (*standalone*); funzionano come client di architetture distribuiti basate su Web API.

Un'app Android non contiene l'intero database dei prodotti o l'algoritmo di intelligenza artificiale: delega queste responsabilità a server remoti (Web Service) tramite il protocollo HTTP/HTTPS. 

Per effettuare chiamate HTTP, il framework Android nativo mette a disposizione classi di basso livello come `HttpURLConnection`. Tuttavia, usare queste API native richiede di gestire manualmente l'apertura degli stream, il cambio di thread, la riconnessione, i timeout e la deserializzazione da stringa JSON a oggetti Kotlin. Per questo motivo nell'industria si utilizzano librerie di livello superiore come **Retrofit** (sviluppata da Square), che a sua volta poggia sul client di rete **OkHttp**.

---

**3. Esempio pratico**
➕ Approfondimento: Confronto concettuale tra la gestione a basso livello (sconsigliata) e l'approccio con libreria/coroutine (consigliato):

```kotlin
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.withContext
import java.io.BufferedReader
import java.io.InputStreamReader
import java.net.HttpURLConnection
import java.net.URL

// Approccio nativo a basso livello (boiler-plate imponente)
suspend fun fetchRawJson(urlString: String): String = withContext(Dispatchers.IO) {
    val url = URL(urlString)
    val connection = url.openConnection() as HttpURLConnection
    try {
        connection.requestMethod = "GET"
        connection.connectTimeout = 5000
        val reader = BufferedReader(InputStreamReader(connection.inputStream))
        reader.readText()
    } finally {
        connection.disconnect()
    }
}
```

---

**4. Dal mondo reale**
Scrivere a mano il codice per aprire e chiudere socket HTTP porta a memory leak, mancata gestione dei timeout e crash quando la connessione cade improvvisamente. Librerie come Retrofit gestiscono in automatico il *connection pooling* (riutilizzo delle connessioni aperte per risparmiare energia) e la disconnessione pulita delle risorse.

---

**5. Collegamenti**
* **Lezione 14 – Asynchronous Programming**: Le richieste HTTP impiegano tempi imprevedibili (>100 ms). Se eseguite sul Main Thread bloccano il rendering provocando la caduta dei frame e l'insorgere del dialogo di ANR.
* **Lezione 16 – Architettura delle App**: Il livello dati (Repository) isola la sorgente remota (Retrofit) rendendola trasparente al resto dell'applicazione.

---

**6. Da ricordare per l'esame**
* **Le app comunicano con i Web Service per ottenere dati dinamici, condividere informazioni e delegare calcoli complessi**.
* **Usare librerie di networking come Retrofit evita il codice boilerplate e gestisce automaticamente connessioni, thread e timeout**.

**Domanda di verifica:**
*Quali sono i motivi principali per cui è sconsigliato usare le API HTTP native di Java/Android anziché Retrofit?*

Risposta:
*Le API native richiedono la gestione manuale di apertura/chiusura connessioni, gestione dei thread di background, timeout, gestione dei codici di errore e parsing del formato JSON, aumentando la probabilità di bug e memory leak.*

---

### Slide 8 – Anatomia di uno scambio HTTP (Anatomy of one HTTP exchange)

**1. Traduzione**
**Anatomia di uno scambio HTTP**

**La richiesta, inviata dall'app:**
```http
GET /employees/1 HTTP/1.1
Host: 10.0.2.2:5000
Accept: application/json
```

**La risposta, inviata dal server:**
```http
HTTP/1.1 200 OK
Content-Type: application/json

{"id": 1, "name": "Mario", "surname": "Rossi"}
```

* **Metodo (`GET`):** cosa vogliamo fare.
* **Path (`/employees/1`):** quale risorsa.
* **Header:** informazioni aggiuntive, come righe "nome: valore", ad es. il formato accettato.
* **Codice di stato (`200`):** com'è andata.
* **Body (Corpo):** i dati stessi, qui in JSON. Anche una richiesta può avere un corpo (ad es. `POST`).
* HTTP è un protocollo testuale: questo è, quasi letteralmente, ciò che viaggia sulla connessione (con HTTPS viene cifrato, ma la struttura è la stessa).
* **Retrofit** scrive la richiesta per noi a partire da un'interfaccia annotata, e **Moshi** legge il corpo.

---

**2. Spiegazione del professore**
HTTP (Hypertext Transfer Protocol) è un protocollo client-server basato sul modello **Richiesta/Risposta** (*Request/Response*).

Una **Richiesta HTTP** inviata dall'app si compone di tre parti:
1. **Request Line**: Metodo HTTP (`GET`, `POST`, ecc.), Path della risorsa e versione del protocollo.
2. **Headers**: Metadati chiave-valore (ad es. `Host`, token di autenticazione `Authorization`, o `Accept` per specificare il formato desiderato).
3. **Body (opzionale)**: Il payload contenente i dati da inviare al server (usato in `POST` o `PUT`).

La **Risposta HTTP** inviata dal server contiene:
1. **Status Line**: Versione del protocollo, codice di stato numerico (es. `200`) e messaggio di esito (`OK`).
2. **Headers**: Metadati del server (ad es. `Content-Type: application/json`).
3. **Body**: I dati restituiti dal server, solitamente codificati in formato JSON.

➕ Approfondimento: In Android l'indirizzo IP `10.0.2.2` è un alias speciale dell'emulatore per fare riferimento al `localhost` (`127.0.0.1`) del PC host su cui è in esecuzione il server di sviluppo.

---

**3. Esempio pratico**
Modellamento concettuale in Kotlin dei dati ricevuti nel Body della risposta:

```kotlin
// Data class che rispecchia la struttura JSON del Body restituito dal server
data class EmployeeResponse(
    val id: Int,
    val name: String,
    val surname: String
)
```

---

**4. Dal mondo reale**
Durante lo sviluppo e la diagnosi dei bug di rete, è indispensabile usare un **Logging Interceptor** (come `HttpLoggingInterceptor` di OkHttp) per stampare sul Logcat di Android Studio l'esatta stringa testuale di Request e Response che viaggia su HTTP.

---

**5. Collegamenti**
* **Lezione 18 – Slide 16 & 19**: Retrofit e Moshi trasformano automaticamente questo scambio testuale HTTP in oggetti Kotlin fortemente tipizzati e chiamate a funzioni `suspend`.

---

**6. Da recordar per l'esame**
* **Una richiesta HTTP si compone di Metodo, Path, Header e Body (opzionale)**.
* **Una risposta HTTP si compone di Codice di stato (Status Code), Header e Body**.
* **L'indirizzo `10.0.2.2` identifica il server locale del PC host dall'interno dell'emulatore Android**.

**Domanda di verifica:**
*Che cos'è l'indirizzo IP 10.0.2.2 nella configurazione di rete dell'emulatore Android?*

Risposta:
*È l'alias di loopback speciale dell'emulatore Android che punta al localhost (127.0.0.1) della macchina host (il PC dello sviluppatore).*

---

### Slide 9 – Metodi HTTP e API REST (HTTP methods and REST APIs)

**1. Traduzione**
**Verso i Web Service: Metodi HTTP**
* **`GET`**: Per recuperare i dati dal server.
* **`POST`**: Per creare nuovi dati sul server.
* **`PUT`**: Per aggiornare dati esistenti sul server.
* **`DELETE`**: Per eliminare dati dal server.

**Metodi HTTP e API REST**
* **REST** (*Representational State Transfer*) è un modo comune per progettare le Web API: l'URL nomina una **risorsa** (un sostantivo, come `employees`), e il **metodo HTTP** indica cosa fare con essa.

| Metodo (*Method*) | URL | Significato (*Meaning*) |
| :--- | :--- | :--- |
| **`GET`** | `/employees` | Recupera la lista di tutti i dipendenti |
| **`GET`** | `/employees/1` | Recupera il dipendente con ID 1 |
| **`GET`** | `/employees/search?surname=ros` | Recupera i dipendenti il cui cognome inizia con "ros" |
| **`POST`** | `/employees` | Crea un nuovo dipendente, inviato nel body |
| **`PUT`** | `/employees/1` | Aggiorna il dipendente 1 |
| **`DELETE`** | `/employees/1` | Elimina il dipendente 1 |

* **`GET` legge soltanto:** chiamarlo due volte non cambia nulla sul server. **La parte dopo "`?`"** è la *query string*: parametri opzionali come coppie nome=valore.

---

**2. Spiegazione del professore**
L'architettura **REST** sfrutta le convenzioni native del protocollo HTTP. Nelle API RESTful:
* Gli **URL** rappresentano le **risorse** mediante sostantivi al plurale (es. `/employees`).
* I **verbi HTTP** rappresentano l'azione (operazioni CRUD - Create, Read, Update, Delete):
  * `GET` = Read (Lettura). È un'operazione **idempotente** e sicura: non deve modificare lo stato del server.
  * `POST` = Create (Creazione). Invia dati nel Body per creare un nuovo record.
  * `PUT` = Update (Aggiornamento). Sostituisce o aggiorna la risorsa identificata.
  * `DELETE` = Delete (Cancellazione). Rimuove la risorsa.

I parametri di filtro vengono passati nell meandro della *Query String* (es. `?surname=ros`), dove il punto interrogativo separa il percorso dell'URL dalle variabili di ricerca.

---

**3. Esempio pratico**
Mappatura delle rotte REST in un'interfaccia di servizio Kotlin per Retrofit:

```kotlin
import retrofit2.http.GET
import retrofit2.http.POST
import retrofit2.http.Body
import retrofit2.http.Query
import retrofit2.http.Path

interface EmployeeApi {
    // GET per ottenere la lista
    @GET("employees")
    suspend fun getAllEmployees(): List<EmployeeResponse>

    // GET con Query Parameter (?surname=ros)
    @GET("employees/search")
    suspend fun searchBySurname(@Query("surname") surname: String): List<EmployeeResponse>

    // POST per creare un nuovo elemento passando il Body
    @POST("employees")
    suspend fun createEmployee(@Body newEmployee: NewEmployeeRequest): EmployeeResponse
}
```

---

**4. Dal mondo reale**
Rispettare la semantica dei verbi HTTP è cruciale: effettuare modifiche al database server tramite una richiesta `GET` è un grave errore architetturale. I proxy web e i browser memorizzano in cache le richieste `GET`; se una `GET` modificasse lo stato, le chiamate successive potrebbero venire blocate o servite dalla cache senza contattare il server.

---

**5. Collegamenti**
* **Lezione 18 – Slide 19**: Come annotare i metodi delle interfacce Retrofit usando `@GET`, `@POST`, `@Path` e `@Query`.

---

**6. Da ricordare per l'esame**
* **In un'architettura REST l'URL identifica la risorsa (sostantivo) e il metodo HTTP definisce l'azione**.
* **`GET` è usato solo per leggere dati ed è un'operazione sicura/idempotente**.
* **`POST` invia i dati nel Body per creare nuove risorse sul server**.

**Domanda di verifica:**
*Qual è la differenza concettuale tra passare un parametro tramite Path (es. /employees/1) e tramite Query String (es. /employees?id=1)?*

Risposta:
*Il Path identifica univocamente una risorsa specifica (l'entità con ID 1), mentre la Query String applica filtri o parametri opzionali ad una collezione di risorse.*

---

### Slide 10 – Codici di stato e formato JSON (Status codes & JSON)

**1. Traduzione**
**Codici di stato: com'è frameworks andata?**

| Codice (*Code*) | Nome (*Name*) | Quando il nostro server lo restituisce (*When returned*) |
| :--- | :--- | :--- |
| **`200`** | OK | La richiesta ha funzionato; il body contiene il risultato |
| **`201`** | Created | Una `POST` ha creato un nuovo dipendente; il body lo contiene |
| **`400`** | Bad Request | La richiesta è malformata, ad es. manca un campo |
| **`404`** | Not Found | Nessun dipendente con quell'ID, o URL errato |
| **`500`** | Internal Server Error | Un bug o un crash nel codice del server |

**La prima cifra indica la famiglia:**
* `2xx`: successo.
* `4xx`: il client ha chiesto qualcosa di errato.
* `5xx`: il server ha fallito.
* Retrofit restituisce il body solo per i codici `2xx`. Qualsiasi altro codice diventa un'eccezione `HttpException` che dobbiamo catturare.

**Il JSON come formato di scambio:**
* **JSON** (*JavaScript Object Notation*) è uno standard aperto testuale e leggero per scambiare dati, leggibile dagli umani.
* È **indipendente dal linguaggio**: Python, Kotlin e la maggior parte dei linguaggi hanno parser.

| JSON | Kotlin |
| :--- | :--- |
| `{ ... }` oggetto | `data class` |
| `[ ... ]` array | `List<...>` |
| `"testo"`, `41`, `true` | `String`, `Int`, `Boolean` |
| `null` | tipo nullable, ad es. `String?` |

---

**2. Spiegazione del professore**
I **Codici di Stato HTTP** (*HTTP Status Codes*) sono numeri a 3 cifre che comunicano l'esito della richiesta:
* **`2xx` (Successo)**: Risposta positiva. `200 OK` per letture o modifiche corrette; `201 Created` a seguito di una `POST`.
* **`4xx` (Errore Client)**: Problema nella richiesta inviata dall'app. `400 Bad Request` (dati malformati o validazione fallita), `401 Unauthorized` (manca l'autenticazione), `404 Not Found` (endpoint o ID inesistente).
* **`5xx` (Errore Server)**: Il server è andato in eccezione indebita (`500 Internal Server Error`) o è irraggiungibile (`503 Service Unavailable`).

Il payload della risposta viaggia in formato **JSON**. La slide mostra la corrispondenza biunivoca tra i tipi di dati JSON e le strutture Kotlin: gli oggetti JSON racchiusi da graffe `{}` diventano `data class`, gli array racchiusi da quadre `[]` diventano `List<T>`, mentre i valori nullo vengono gestiti nativamente con il *Null Safety* di Kotlin mediante tipi *nullable* (es. `String?`).

---

**3. Esempio pratico**
Corrispondenza tra una risposta JSON e la relativa data class Kotlin:

```json
// Risposta JSON ricevuta dal server
{
  "id": 101,
  "title": "Lezione 18",
  "is_published": true,
  "notes": null
}
```

```kotlin
// Data class Kotlin equivalente
data class LessonResponse(
    val id: Int,
    val title: String,
    val is_published: Boolean,
    val notes: String? // Mappato come nullable perché in JSON è null
)
```

---

**4. Dal mondo reale**
Retrofit converte automaticamente le risposte HTTP con codice `2xx` negli oggetti dati attesi. Se il server risponde con un codice `4xx` o `5xx`, Retrofit solleva una `HttpException`. Se l'app non gestisce l'eccezione con un blocco `try-catch`, l'applicazione andrà incontro a un crash fatale.

---

**5. Collegamenti**
* **Lezione 4 – Kotlin Basics & Null Safety**: La gestione dei tipi *nullable* (`T?`) di Kotlin si sposa perfettamente con l'eventuale presenza di valori `null` nelle risposte JSON.
* **Lezione 18 – Slide 22**: Gestione degli errori di rete e dei codici di stato nel ViewModel tramite `try-catch`.

---

**6. Da ricordare per l'esame**
* **I codici 2xx indicano successo, 4xx errore del client (app) e 5xx errore interno del server**.
* **Retrofit solleva una `HttpException` per tutti i codici diversi da 2xx**.
* **Nel mapping JSON-Kotlin: le graffe `{}` corrispondono alle `data class`, le quadre `[]` a `List<T>` e `null` ai tipi nullable `T?`**.

**Domanda di verifica:**
*Cosa succede in Retrofit se il server risponde con un codice HTTP 404 Not Found?*

Risposta:
*Retrofit non restituisce l'oggetto convertito ma solleva un'eccezione di tipo `HttpException`, che deve essere catturata dall'applicazione tramite un blocco `try-catch` per evitare il crash.*

---

### Slide 11 – Testare il Web Service prima dell'app (Test the server before writing the app)

**1. Traduzione**
**Testa il server prima di scrivere l'app**

**Richieste GET: apri questi indirizzi in un browser sul PC:**
```text
http://127.0.0.1:5000/employees
http://127.0.0.1:5000/employees/1
http://127.0.0.1:5000/employees/search?surname=ros
```

**Richiesta POST: da un terminale con `curl` (macOS / Linux):**
```bash
curl -X POST http://127.0.0.1:5000/employees \
     -H "Content-Type: application/json" \
     -d '{"name": "Luca", "surname": "Verdi", "salary": 30000, "age": 35}'
```

* **Perché testare prima:** se il browser mostra il JSON, il server è corretto e qualsiasi problema successivo risiederà nell'app Android.
* **Su Windows** la sintassi delle virgolette di `curl` differisce: usa Postman o l'estensione Thunder Client per VS Code, oppure testa la `POST` direttamente dall'app.

---

**2. Spiegazione del professore**
Questa slide fornisce una regola metodologica fondamentale per la diagnosi dei problemi nel software distribuito: **Isolamento delle responsabilità**.

Quando un'app Android non mostra i dati scaricati dalla rete, le cause possono risiedere in due ambiti completamente distinti:
1. **Lato Server**: Il Web Service ha un bug, non è avviato o risponde con un JSON errato.
2. **Lato Client (Android)**: Mancano i permessi di rete, l'URL base è sbagliato, o la data class Kotlin non coincide con i campi JSON.

Testando prima le API direttamente dal PC (usando il browser per le chiamate `GET` o client HTTP come Postman/cURL per le chiamate `POST`), si isola il server. Se il server risponde correttamente sul PC, qualsiasi errore riscontrato durante lo sviluppo Android sarà imputabile esclusivamente al codice Kotlin o alla configurazione dell'app.

---

**3. Esempio pratico**
Comando cURL per testare l'invio di dati in formato JSON dal terminale di sviluppo:

```bash
# Esecuzione di una chiamata POST per verificare la creazione di un record
curl -i -X POST http://127.0.0.1:5000/employees \
     -H "Content-Type: application/json" \
     -d '{"name":"Marco","surname":"Picone","salary":40000,"age":40}'
```

---

**4. Dal mondo reale**
In ambito aziendale si utilizzano strumenti come **Postman**, **Insomnia** o **Swagger/OpenAPI** per documentare ed eseguire test automatici sugli endpoint prima ancora che il team di sviluppo mobile inizi a scrivere la prima riga di codice Android.

---

**5. Collegamenti**
* **Lezione 18 – Slide 22**: Logcat e messaggi di errore tipici quando la connessione al server locale `10.0.2.2` fallisce.

---

**6. Da ricordare per l'esame**
* **Testare gli endpoint HTTP indipendentemente dall'app (tramite browser o cURL) permette di isolare i bug lato server da quelli lato client**.
* **`127.0.0.1` viene usato nei test dal PC host, mentre dall'emulatore Android si deve usare `10.0.2.2`**.

**Domanda di verifica:**
*Qual è il vantaggio pratico di testare un'API REST tramite browser o Postman prima di implementare Retrofit nell'app Android?*

Risposta:
*Permette di verificare la correttezza del server e della struttura del JSON restituito; se il test ha successo, qualsiasi malfunzionamento successivo è sicuramente localizzato nel codice dell'applicazione Android.*

---

### Slide 12 – Introduzione a Retrofit (Retrofit)

**1. Traduzione**
**Retrofit**
* Libreria di networking che trasforma la tua API HTTP in un'interfaccia Kotlin e Java.
* Consente l'elaborazione di richieste e risposte convertendole in oggetti adatti all'uso da parte delle tue app.
  * Fornisce supporto di base per il parsing dei tipi di risposta comuni, come XML e JSON.
  * Può essere estesa per supportare altri tipi di risposta.

**Perché usare Retrofit?**
* Si basa su librerie standard del settore, come **OkHttp**, che offrono:
  * Supporto a HTTP/2.
  * *Connection pooling* (gestione efficiente del pool di connessioni).
  * Caching delle risposte e sicurezza avanzata.
* Libera lo sviluppatore dalla configurazione dell'infrastruttura necessaria per eseguire una richiesta.

---

**2. Spiegazione del professore**
**Retrofit** è la libreria *de facto* per la gestione della rete nello sviluppo Android moderno.

Il suo funzionamento si basa su un pattern architetturale brillante: anziché far scrivere allo sviluppatore il codice imperativo per aprire la connessione, comporre le intestazioni e leggere gli stream, Retrofit richiede soltanto di definire un'**interfaccia Kotlin** con metodi annotati (`@GET`, `@POST`, ecc.).

In fase di esecuzione, Retrofit utilizza il pattern **Proxy** per generare automaticamente l'implementazione concreta di quell'interfaccia. Inoltre, Retrofit si affida a **OkHttp** come motore di trasporto HTTP sottostante, ereditando funzionalità avanzate come la gestione trasparente della cache, il riutilizzo delle connessioni aperte (*connection pooling*) e il supporto a HTTP/2.

---

**3. Esempio pratico**
Definizione di base di un'interfaccia Retrofit in Kotlin:

```kotlin
import retrofit2.http.GET
import retrofit2.http.Path

// 1. Definiamo l'interfaccia dell'API
interface NewsApiService {
    @GET("v2/top-headlines")
    suspend fun getTopHeadlines(): List<ArticleResponse>

    @GET("v2/articles/{id}")
    suspend fun getArticleById(@Path("id") articleId: String): ArticleResponse
}
```

---

**4. Dal mondo reale**
Prima dell'avvento di Retrofit (e di Volley), gli sviluppatori Android dovevano scrivere centinaia di righe di codice ripetitivo con `AsyncTask` e `HttpURLConnection`. Retrofit ha ridotto questo sforzo a poche righe di interfaccia dichiarativa, migliorando drasticamente la leggibilità del codice e azzerando una classe intera di bug di memoria.

---

**5. Collegamenti**
* **Design Pattern (Lezioni 6 & 7)**: Retrofit applica internamente il pattern **Proxy** per istanziare l'interfaccia definita dallo sviluppatore, e il pattern **Abstract Factory** / **Builder** (`Retrofit.Builder()`) per la propria costruzione.
* **Lezione 18 – Slide 13 & 20**: Come assemblare l'oggetto Retrofit integrando il convertitore Moshi per il parsing JSON.

---

**6. Da ricordare per l'esame**
* **Retrofit trasforma un'interfaccia dichiarativa Kotlin in un client HTTP perfettamente funzionante**.
* **Poggia su OkHttp per la gestione di basso livello delle connessioni, del caching e di HTTP/2**.
* **Supporta estensioni di conversione (Converter Factories) come Moshi o Gson per il parsing automatico del formato JSON**.

**Domanda di verifica:**
*Qual è la relazione tra Retrofit e OkHttp all'interno dello stack di networking in Android?*

Risposta:
*Retrofit agisce come strato di astrazione di alto livello che trasforma l'interfaccia Kotlin in richieste HTTP, mentre OkHttp è il client sottostante che esegue concretamente le connessioni di rete, la gestione dei socket e il caching.*

---

### Slide 13 – Come tutto si incastra: dalla schermata al server (How everything fits: from the screen to the server)

**1. Traduzione**
**Come tutto si incastra: dalla schermata al server**
| **In uscita (*Going out*)** | **In ritorno (*Coming back*)** |
| :--- | :--- |
| **1.** Il ViewModel chiama il repository all'interno di `viewModelScope`. | **4.** Il server risponde con un codice di stato e un corpo JSON. |
| **2.** Il repository chiama una funzione *suspend* del servizio Retrofit. | **5.** Il **convertitore** (Moshi) trasforma il JSON in oggetti Kotlin. |
| **3.** Retrofit costruisce la richiesta HTTP; OkHttp la invia su un thread di background. | **6.** La funzione *suspend* li restituisce; il ViewModel aggiorna lo stato e Compose ricompone. |

* Stessa struttura delle lezioni precedenti: lì il repository parlava con Room, qui parla con Retrofit. Il ViewModel e la schermata non notano la differenza.

**Gradle: plugin e dipendenze**
In `build.gradle.kts` (Modulo `:app`):
```kotlin
plugins {
    id("com.google.devtools.ksp")
}
dependencies {
    implementation("com.squareup.retrofit2:retrofit:3.0.0")
    implementation("com.squareup.retrofit2:converter-moshi:3.0.0")
    implementation("com.squareup.moshi:moshi:1.15.2")
    ksp("com.squareup.moshi:moshi-kotlin-codegen:1.15.2")
    implementation("androidx.lifecycle:lifecycle-viewmodel-compose:2.9.3")
}
```

**2. Spiegazione del professore**
Questa slide illustra l'architettura a strati completa di un'applicazione Android orientata alla rete. 
Il flusso dati segue due direzioni:
1. **Flusso in uscita**: L'utente interagisce con la UI. Il ViewModel cattura l'evento e avvia una coroutine nel suo `viewModelScope`. Il ViewModel invoca una funzione *suspend* del Repository, il quale delega la chiamata all'interfaccia del servizio Retrofit. Retrofit trasmette la richiesta a OkHttp, che esegue la connessione su un thread di background.
2. **Flusso in ritorno**: Il server web risponde con un codice di stato e un payload JSON. OkHttp riceve la risposta e la passa al convertitore Moshi, che la trasforma in oggetti dati Kotlin. La funzione *suspend* restituisce l'oggetto al ViewModel, il quale aggiorna la variabile di stato (`UiState`), innescando la ricomposizione (*recomposition*) della vista in Jetpack Compose.

L'aspetto fondamentale è la **separazione delle responsabilità**: la UI e il ViewModel non sanno se i dati arrivino da un database Room o da un server HTTP.

**3. Esempio pratico**
Configurazione del file `build.gradle.kts` per includere Retrofit e Moshi tramite KSP (Kotlin Symbol Processing):

```kotlin
// app/build.gradle.kts
plugins {
    alias(libs.plugins.android.application)
    alias(libs.plugins.kotlin.android)
    id("com.google.devtools.ksp")
}

dependencies {
    implementation("com.squareup.retrofit2:retrofit:2.9.0")
    implementation("com.squareup.retrofit2:converter-moshi:2.9.0")
    implementation("com.squareup.moshi:moshi:1.15.0")
    ksp("com.squareup.moshi:moshi-kotlin-codegen:1.15.0")
    implementation("androidx.lifecycle:lifecycle-viewmodel-compose:2.8.0")
}
```

**4. Dal mondo reale**
L'uso di KSP al posto del vecchio `kapt` consente di analizzare le annotazioni e generare gli adapter JSON direttamente in fase di compilazione, migliorando le prestazioni dell'app ed eliminando l'uso della *reflection* Java a runtime.

**5. Collegamenti**
* **Lezione 16 – Architettura delle App**: L'organizzazione in UI Layer, Domain Layer e Data Layer ricalca la medesima struttura vista con Room.
* **Lezione 14 – Coroutine e Dispatcher**: OkHttp gestisce un pool di thread dedicati all'I/O (`Dispatchers.IO`), garantendo la fluidità del Main Thread.

**6. Da ricordare per l'esame**
* **Il flusso di chiamata va da UI -> ViewModel -> Repository -> Retrofit Service -> Server HTTP e viceversa**.
* **Il ViewModel e la UI non conoscono l'origine dei dati; il Repository astrae la sorgente (Room o Retrofit)**.
* **KSP genera a tempo di compilazione gli adapter Moshi per convertire il JSON in data class Kotlin**.

**Domanda di verifica:**
*Cosa garantisce che l'interfaccia utente in Compose non si blocchi durante una chiamata di rete gestita da Retrofit?*

Risposta:
*Il fatto che le funzioni dell'interfaccia Retrofit siano dichiarate con la parola chiave `suspend` ed eseguite in una coroutine (`viewModelScope`), delegando la connessione a OkHttp su thread di background.*

---

### Slide 14 – Manifest: internet e HTTP in chiaro (Manifest: internet, and plain HTTP to our PC)

**1. Traduzione**
**Manifest: Internet e HTTP in chiaro verso il nostro PC**
```xml
<uses-permission android:name="android.permission.INTERNET" />
```
* **`INTERNET`** è un permesso normale (*normal permission*): dichiararlo nel manifest è sufficiente.
* **Android blocca l'HTTP in chiaro (*plain HTTP*)** di default; è consentito solo l'HTTPS. Il nostro server Flask usa HTTP, quindi lo consentiamo per un solo indirizzo.
* **`10.0.2.2`** è l'alias dell'emulatore per indicare il PC host. All'interno dell'emulatore, `127.0.0.1` rappresenta l'emulatore stesso.
* **Telefono reale (*Real phone*)**: aggiungi un tag `<domain>` con l'IP del PC sulla stessa rete Wi-Fi.
* Per effettuare richieste HTTP verso un web service non cifrato, aggiungi in `AndroidManifest.xml` (dentro `<application>`):
```xml
android:usesCleartextTraffic="true"
```

**2. Spiegazione del professore**
In questa slide esaminiamo due requisiti fondamentali del file Manifest per il networking:
1. **Permesso `INTERNET`**: Appartiene ai permessi *Normal*, quindi non richiede l'approvazione dell'utente a runtime.
2. **Politica sul Traffico in Chiaro (*Cleartext Traffic Policy*)**: Da Android 9 (API level 28), il sistema blocca il traffico HTTP non cifrato. Durante lo sviluppo locale con un server Flask su PC, occorre impostare `android:usesCleartextTraffic="true"` per evitare il blocco di sicurezza.

Ricordate la regola degli IP: dall'emulatore Android, l'IP `127.0.0.1` punta all'emulatore stesso; per raggiungere il server in esecuzione sul PC di sviluppo si deve usare l'IP `10.0.2.2`.

**3. Esempio pratico**
```xml
<manifest xmlns:android="http://schemas.android.com/apk/res/android">

    <!-- Permesso Normal per accedere alla rete -->
    <uses-permission android:name="android.permission.INTERNET" />

    <application
        android:allowBackup="true"
        android:icon="@mipmap/ic_launcher"
        android:label="@string/app_name"
        <!-- Abilita il traffico HTTP in chiaro per test locali -->
        android:usesCleartextTraffic="true"
        android:theme="@style/Theme.MyApplication">
        
        <activity
            android:name=".MainActivity"
            android:exported="true">
            <intent-filter>
                <action android:name="android.intent.action.MAIN" />
                <category android:name="android.intent.category.LAUNCHER" />
            </intent-filter>
        </activity>
    </application>
</manifest>
```

**4. Dal mondo reale**
In produzione, disabilitare la protezione HTTPS impostando `usesCleartextTraffic="true"` espone gli utenti ad attacchi Man-In-The-Middle (MITM). Nelle app destinate al Google Play Store si utilizza HTTPS oppure un file `network_security_config.xml` per limitare il traffico HTTP solo a domini interni di test.

**5. Collegamenti**
* **Lezione 18 – Slide 5**: Classificazione del permesso `INTERNET` tra i permessi di tipo *Normal*.
* **Lezione 10 – Il Manifest come contratto dichiarativo**: Ruolo di `AndroidManifest.xml` nella dichiarazione dei permessi dell'app.

**6. Da ricordare per l'esame**
* **`10.0.2.2` è l'indirizzo IP usato dall'emulatore Android per fare riferimento a `localhost` sul PC host**.
* **Da Android 9 (API 28) il traffico HTTP in chiaro è disabilitato di default e richiede `android:usesCleartextTraffic="true"`**.

**Domanda di verifica:**
*Perché l'uso dell'IP 127.0.0.1 all'interno dell'emulatore non consente di contattare il server locale in esecuzione sul PC dello sviluppatore?*

Risposta:
*Perché 127.0.0.1 identifica l'interfaccia di loopback dell'emulatore stesso; per puntare al localhost della macchina host occorre utilizzare l'alias di rete 10.0.2.2.*

---

### Slide 15 – Codifica JSON con Moshi (JSON encoding with Moshi)

**1. Traduzione**
**Il JSON come data class Kotlin**
```kotlin
@JsonClass(generateAdapter = true)
data class Employee(
    val id: Int,
    val name: String,
    val surname: String,
    val salary: Int,
    val age: Int
)

// Ciò che l'app invia con la POST: nessun ID ancora presente
@JsonClass(generateAdapter = true)
data class NewEmployee(
    val name: String,
    val surname: String,
    val salary: Int,
    val age: Int
)
```
* **Moshi** è una libreria JSON che converte il JSON in oggetti e gli oggetti in JSON.
* **I nomi devono coincidere**: ogni proprietà ha lo stesso nome della chiave JSON restituita dal server.
* **`@JsonClass(generateAdapter = true)`**: KSP legge l'annotazione durante la compilazione e genera un *adapter* (classe di conversione) che copia ciascuna chiave JSON nella proprietà corrispondente.
* **Ogni classe** letta o scritta da Moshi necessita di questa annotazione.

**2. Spiegazione del professore**
Moshi converte le stringhe JSON in istanze di `data class` Kotlin. L'annotazione `@JsonClass(generateAdapter = true)` indica al compilatore (tramite KSP) di generare il codice di parsing in fase di build.

Notate la differenza modellistica tra le due classi:
* `Employee`: include il campo `id` generato dal server durante una lettura (`GET`).
* `NewEmployee`: omette l'campo `id` perché viene usata nelle richieste di creazione (`POST`) in cui l'ID non è ancora stato assegnato dal backend.

**3. Esempio pratico**
Mappatura di chiavi JSON in convenzione `snake_case` verso proprietà Kotlin in `camelCase` tramite `@Json`:

```kotlin
import com.squareup.moshi.Json
import com.squareup.moshi.JsonClass

@JsonClass(generateAdapter = true)
data class Employee(
    @Json(name = "id") val id: Int,
    @Json(name = "first_name") val name: String,
    @Json(name = "last_name") val surname: String,
    val salary: Int,
    val age: Int
)
```

**4. Dal mondo reale**
Un errore comune in produzione è il `JsonDataException`. Se il server restituisce `null` per un campo JSON che nella `data class` è dichiarato non-nullable (`val name: String`), Moshi solleverà un'eccezione. Per evitare crash, le proprietà che potrebbero mancare nel JSON vanno dichiarate come nullable (`String?`).

**5. Collegamenti**
* **Lezione 4 – Kotlin Data Classes & Null Safety**: Integrazione delle `data class` e gestione dei tipi nullable.
* **Lezione 13 – Room Persistence**: L'annotazione `@JsonClass` segue la stessa logica dell'annotazione `@Entity` usata in Room.

**6. Da ricordare per l'esame**
* **Moshi converte le stringhe JSON in oggetti Kotlin e viceversa**.
* **`@JsonClass(generateAdapter = true)` evita l'uso della reflection generando gli adapter a tempo di compilazione**.
* **L'annotazione `@Json(name = "...")` consente di mappare nomi di chiavi JSON differenti dalle proprietà Kotlin**.

**Domanda di verifica:**
*Qual è il ruolo dell'annotazione @JsonClass(generateAdapter = true) in Moshi?*

Risposta:
*Indica a KSP di generare a tempo di compilazione una classe JsonAdapter dedicata per la deserializzazione/serializzazione del JSON, garantendo elevate prestazioni senza ricorrere alla reflection a runtime.*

---

### Slide 16 – Definire il servizio Retrofit (Define the service: one method per endpoint)

**1. Traduzione**
**Definire il servizio: un metodo per endpoint**
```kotlin
interface EmployeeService {
    @GET("employees")
    suspend fun getEmployees(): List<Employee>

    @GET("employees/{id}")
    suspend fun getEmployee(@Path("id") id: Int): Employee

    @GET("employees/search") // diventa employees/search?surname=lastname
    suspend fun search(@Query("surname") lastname: String): List<Employee>

    @POST("employees")
    suspend fun addEmployee(@Body employee: NewEmployee): Employee
}
```
* Ogni metodo dell'interfaccia rappresenta un endpoint del server web:
  * **Il metodo HTTP** (`@GET`, `@POST`, ecc.).
  * **Il percorso relativo (*relative path*)**, aggiunto all'URL di base.
  * **I parametri** (`@Path`, `@Query`, `@Body`).
  * **Il tipo di ritorno**, convertito da Moshi.
  * **`suspend`**: la chiamata non blocca mai la UI.
* Con `@Path` definisci un URL dinamico.
* Con `@Body` invii dati nel corpo della richiesta.
* Con `@Query` aggiungi parametri alla query string.

**2. Spiegazione del professore**
In Retrofit le API HTTP si modellano tramiteun'**interfaccia Kotlin dichiarativa**. 

Analizziamo le annotazioni:
1. `@GET("employees/{id}")` con `@Path("id")`: Sostituisce il segnaposto `{id}` nell'URL (es. `/employees/5`).
2. `@GET("employees/search")` con `@Query("surname")`: Aggiunge un parametro in coda all'URL (es. `/employees/search?surname=Rossi`).
3. `@POST("employees")` con `@Body`: Invia l'oggetto serializzato nel corpo della richiesta HTTP.
4. **Parola chiave `suspend`**: Rende la funzione eseguibile solo all'interno di una coroutine, delegando l'I/O di rete ai thread di background.

**3. Esempio pratico**
```kotlin
import retrofit2.http.GET
import retrofit2.http.POST
import retrofit2.http.Path
import retrofit2.http.Query
import retrofit2.http.Body

interface EmployeeService {
    @GET("employees")
    suspend fun getEmployees(): List<Employee>

    @GET("employees/{id}")
    suspend fun getEmployee(@Path("id") id: Int): Employee

    @GET("employees/search")
    suspend fun search(@Query("surname") lastname: String): List<Employee>

    @POST("employees")
    suspend fun addEmployee(@Body employee: NewEmployee): Employee
}
```

**4. Dal mondo reale**
L'introduzione delle funzioni `suspend` nelle interfacce Retrofit ha sostituito il vecchio pattern a callback (`Call<T>.enqueue`), consentendo di scrivere codice di rete asincrono in uno stile sequenziale, pulito e leggibile.

**5. Collegamenti**
* **Lezione 18 – Slide 9**: Corrispondenza con le API REST e i verbi HTTP.
* **Lezione 14 – Coroutine**: Utilizzo della parola chiave `suspend` per sospendere l'esecuzione in attesa della risposta di rete.

**6. Da ricordare per l'esame**
* **`@Path` sostituisce un valore dinamico all'interno del percorso dell'URL**.
* **`@Query` appende parametri nella query string dell'URL (`?chiave=valore`)**.
* **`@Body` inserisce l'oggetto serializzato nel corpo della richiesta `POST`/`PUT`**.
* **Tutti i metodi dell'interfaccia devono essere dichiarati con `suspend`**.

**Domanda di verifica:**
*Qual è la differenza tra l'uso dell'annotazione @Path e l'uso di @Query in Retrofit?*

Risposta:
*@Path sostituisce un segnaposto dinamico all'interno della struttura dell'URL (es. /employees/{id}), mentre @Query aggiunge parametri di filtraggio nella query string in coda all'URL (es. /employees?surname=Rossi).*

---

### Slide 17 – Creazione dell'oggetto Retrofit (Create the Retrofit object and the service)

**1. Traduzione**
**Creare l'oggetto Retrofit e il servizio**
```kotlin
object Network {
    // Da emulatore a PC host. Deve terminare con la barra "/"
    private const val BASE_URL = "http://10.0.2.2:5000/"

    private val moshi = Moshi.Builder().build()

    private val retrofit = Retrofit.Builder()
        .baseUrl(BASE_URL)
        .addConverterFactory(MoshiConverterFactory.create(moshi))
        .build()

    val employeeService: EmployeeService =
        retrofit.create(EmployeeService::class.java)
}
```
* **`Retrofit.Builder()`** è un *factory method* per configurare un oggetto tramite chiamate a catena (`.baseUrl`, `.addConverterFactory`) e crearlo con `.build()`.
* **Il convertitore** (Moshi) traduce tra JSON e oggetti Kotlin.
* **`create(EmployeeService::class.java)`**: genera l'implementazione dell'interfaccia che effettua le chiamate HTTP.
* **`object`** dichiara un *Singleton*: Retrofit è oneroso da creare, quindi viene istanziato una sola volta e riutilizzato tramite `Network.employeeService`.

**2. Spiegazione del professore**
Questa slide unisce tre concetti chiave:
1. **Pattern Builder**: `Retrofit.Builder()` assembla gradualmente il client HTTP.
2. **Sintassi dell'URL base**: `BASE_URL` **deve terminare obbligatoriamente con la barra `/`**. Dimenticare la barra causa un'eccezione `IllegalArgumentException` all'avvio.
3. **Pattern Singleton e Proxy**: Racchiudere il client in un `object` evita allocazioni di memoria ripetute. La chiamata `retrofit.create()` sfrutta il pattern **Proxy** per generare l'implementazione dell'interfaccia.

**3. Esempio pratico**
```kotlin
import com.squareup.moshi.Moshi
import retrofit2.Retrofit
import retrofit2.converter.moshi.MoshiConverterFactory

object Network {
    private const val BASE_URL = "http://10.0.2.2:5000/"

    private val moshi = Moshi.Builder().build()

    private val retrofit = Retrofit.Builder()
        .baseUrl(BASE_URL)
        .addConverterFactory(MoshiConverterFactory.create(moshi))
        .build()

    val employeeService: EmployeeService by lazy {
        retrofit.create(EmployeeService::class.java)
    }
}
```

**4. Dal mondo reale**
Nelle architetture aziendali si impiegano librerie di Dependency Injection come **Hilt** per gestire il client Retrofit come componente `@Singleton`, facilitando i test e l'isolamento del codice.

**5. Collegamenti**
* **Design Pattern (Lezioni 6 & 7)**: Integrazione dei pattern **Singleton** (`object`), **Builder** e **Proxy**.
* **Lezione 18 – Slide 11**: Utilizzo di `10.0.2.2` per connettere l'emulatore al server locale del PC.

**6. Da ricordare per l'esame**
* **L'URL di base (`BASE_URL`) deve terminare obbligatoriamente con il carattere `/`**.
* **`Retrofit.Builder()` applica il Builder Pattern per assemblare la configurazione di rete**.
* **L'uso di `object` garantisce l'esistenza di un'unica istanza del client (Singleton)**.

**Domanda di verifica:**
*Cosa accade se il valore di BASE_URL passato a Retrofit.Builder() non termina con il carattere '/'?*

Risposta:
*Retrofit solleva un'eccezione a tempo di esecuzione (IllegalArgumentException) specificando che l'URL di base deve terminare con una barra finale.*

---

### Slide 18 – Esempio pratico: Il Repository (Practical example: The repository)

**1. Traduzione**
**Il repository: la rete dietro una sola porta**
```kotlin
class EmployeeRepository(
    private val service: EmployeeService
) {
    suspend fun getEmployees(): List<Employee> =
        service.getEmployees()

    suspend fun addEmployee(employee: NewEmployee): Employee =
        service.addEmployee(employee)
}
```
* **Stesso ruolo delle lezioni precedenti**: il ViewModel interroga il repository senza conoscere l'origine dei dati.
* **Il servizio viene iniettato** attraverso il costruttore (*Dependency Injection*).
* **Utile per l'estendibilità**: in questa classe si inserisce un'eventuale cache locale con Room per il supporto offline.

**2. Spiegazione del professore**
La classe `EmployeeRepository` applica il **Repository Pattern** per il livello dati di rete. Riceve l'interfaccia `EmployeeService` tramite iniezione nel costruttore.

Questa astrazione garantisce due vantaggi:
1. **Isolamento del ViewModel**: Il ViewModel non possiede riferimenti diretti a Retrofit. Se la sorgente dati cambia o si integra un database Room locale, si modifica soltanto il Repository senza toccare ViewModel o UI.
2. **Testabilità**: È possibile passare un servizio di test (*mock*) al Repository senza effettuare vere chiamate HTTP.

**3. Esempio pratico**
```kotlin
class EmployeeRepository(
    private val service: EmployeeService
) {
    suspend fun getEmployees(): List<Employee> {
        return service.getEmployees()
    }

    suspend fun addEmployee(employee: NewEmployee): Employee {
        return service.addEmployee(employee)
    }
}
```

**4. Dal mondo reale**
Nelle app *Offline-First*, il Repository consulta prima il database Room locale per restituire subito i dati alla UI, avviando in background la chiamata Retrofit per aggiornare la cache locale non appena arriva la risposta dal server.

**5. Collegamenti**
* **Lezione 16 – Architettura delle App**: Ruolo del Repository nel Data Layer per separare l'accesso ai dati dalla logica di presentazione.
* **Lezione 13 – Room Persistence**: Analogia tra l'iniezione del DAO per i dati locali e l'iniezione del servizio Retrofit per i dati remoti.

**6. Da ricordare per l'esame**
* **Il Repository nasconde la sorgente dati (Retrofit o Room) al ViewModel**.
* **Le dipendenze del servizio di rete vengono passate al costruttore del Repository (Dependency Injection)**.

**Domanda di verifica:**
*Qual è il vantaggio di interporre un Repository tra il ViewModel e il servizio Retrofit?*

Risposta:
*Separa la gestione dei dati dalla UI; se si modifica la libreria di networking o si aggiunge un database locale per il supporto offline, il ViewModel rimane completamente inalterato.*

---

### Slide 19 – Tre situazioni della schermata (Three things the screen can show)

**1. Traduzione**
**Tre cose che la schermata può mostrare**
```kotlin
data class EmployeesUiState(
    val isLoading: Boolean = false,
    val employees: List<Employee> = emptyList(),
    val error: String? = null
)

class EmployeesViewModel(
    private val repo: EmployeeRepository
) : ViewModel() {
    var uiState by mutableStateOf(EmployeesUiState())
        private set

    init {
        load() // primo download quando il ViewModel viene creato
    }

    // fun load() … slide successiva
}
```
* **Una richiesta di rete può richiedere tempo o fallire**, quindi la schermata ha tre situazioni: caricamento (*loading*), dati pronti, errore.
* **Lo stato della UI descrive la situazione**: `isLoading`, lista `employees`, messaggio `error`.
* **Stato gestito via `private set`**: leggibile dall'esterno, modificabile solo dal ViewModel.
* **`init`** avvia il caricamento iniziale una sola volta; alla rotazione dello schermo il ViewModel viene riutilizzato senza ripetere la richiesta.

**2. Spiegazione del professore**
La gestione dei dati remoti richiede di modellare **tre stati della UI**:
1. **Caricamento (`isLoading = true`)**: mostra un indicatore di progresso (`CircularProgressIndicator`).
2. **Successo (`employees = List<...>`)**: mostra i dati scaricati nella vista.
3. **Errore (`error = "Messaggio"`)**: mostra un messaggio di errore e un pulsante di riprova (*Retry*).

Questi stati vengono raggruppati in un'unica data class immutabile (`EmployeesUiState`). Nel ViewModel lo stato è protetto da `private set` per garantire il principio del **Single Source of Truth**. Avviare il caricamento nel blocco `init` assicura che il download avvenga una sola volta, poiché il ViewModel sopravvive ai cambi di orientamento del dispositivo.

**3. Esempio pratico**
```kotlin
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.setValue
import androidx.lifecycle.ViewModel

data class EmployeesUiState(
    val isLoading: Boolean = false,
    val employees: List<Employee> = emptyList(),
    val error: String? = null
)

class EmployeesViewModel(
    private val repo: EmployeeRepository
) : ViewModel() {

    var uiState by mutableStateOf(EmployeesUiState())
        private set

    init {
        load()
    }

    fun load() {
        // Implementato nella slide 20
    }
}
```

**4. Dal mondo reale**
Includere gli stati di caricamento ed errore in un unico oggetto dati impedisce lo scaturire di stati inconsistenti (ad esempio, visualizzare contemporaneamente l'indicatore di caricamento ed il messaggio di errore).

**5. Collegamenti**
* **Lezione 16 – ViewModel e UiState**: Modellamento dello stato della schermata come singola sorgente di verità.
* **Lezione 12 – Jetpack Compose State**: La ricomposizione dell'interfaccia scatenata dalle modifiche a `mutableStateOf`.

**6. Da ricordare per l'esame**
* **Lo stato della UI di rete deve gestire tre condizioni: caricamento, successo ed errore**.
* **L'avvio del download nel blocco `init` del ViewModel evita richieste duplicate ad ogni rotazione**.
* **L'uso di `private set` impedisce la modifica diretta dello stato da parte delle composabili UI**.

**Domanda di verifica:**
*Perché l'avvio della chiamata di rete nel blocco init del ViewModel impedisce il rieseguire della richiesta durante la rotazione dello schermo?*

Risposta:
*Perché il ViewModel sopravvive alla distruzione e ricreazione dell'Activity; il suo blocco init viene eseguito solo la prima volta che l'istanza viene creata.*

---

### Slide 20 – Scaricare la lista e gestire i fallimenti (Downloading the list, and catching failures)

**1. Traduzione**
**Scaricare la lista e catturare i fallimenti**
```kotlin
fun load() {
    viewModelScope.launch {
        uiState = uiState.copy(isLoading = true, error = null)
        try {
            val list = repo.getEmployees() // si sospende fino alla risposta
            uiState = uiState.copy(isLoading = false, employees = list)
        } catch (e: IOException) { // nessuna rete, server spento, timeout
            uiState = uiState.copy(isLoading = false, error = "Impossibile raggiungere il server")
        } catch (e: HttpException) { // risposta del server con codice 4xx o 5xx
            uiState = uiState.copy(isLoading = false, error = "Errore del server")
        }
    }
}
```
* **Prima della richiesta** lo stato indica caricamento; al termine contiene i dati o l'errore.
* **Senza `try-catch`** un fallimento fa esplodere l'app con un crash. Con il `try-catch`, l'errore viene convertito in uno stato della UI.

**Possibili errori di rete**
| **Cosa succede** | **Eccezione Retrofit** | **Cosa mostrare all'utente** |
| :--- | :--- | :--- |
| Nessuna connessione, server spento, timeout | `IOException` | "Impossibile raggiungere il server" + pulsante Riprova |
| Risposta HTTP 404 o 500 | `HttpException` (con `e.code()`) | "Errore del server: 500" |
| JSON non conforme alla data class | `JsonDataException` (Moshi) | Bug da correggere nel codice |
| Richiesta completata | Restituisce gli oggetti | La lista dati |

**2. Spiegazione del professore**
In questa slide gestiamo le eccezioni nelle coroutine tramite il blocco `try-catch`.

Retrofit suddivide i fallimenti in due categorie principali:
1. **`IOException`**: Il client non riesce a connettersi al server (assenza di rete, timeout, server spento).
2. **`HttpException`**: Il server viene raggiunto, ma risponde con un codice di errore HTTP (`4xx` o `5xx`).

Catturando le eccezioni, evitiamo il crash dell'applicazione e convertiamo il fallimento in un aggiornamento visivo dello stato (`uiState.copy(error = ...)`), permettendo all'utente di tentare un nuovo caricamento.

**3. Esempio pratico**
```kotlin
import androidx.lifecycle.viewModelScope
import kotlinx.coroutines.launch
import retrofit2.HttpException
import java.io.IOException

fun loadEmployees() {
    viewModelScope.launch {
        uiState = uiState.copy(isLoading = true, error = null)
        
        try {
            val resultList = repo.getEmployees()
            uiState = uiState.copy(
                isLoading = false,
                employees = resultList
            )
        } catch (e: IOException) {
            uiState = uiState.copy(
                isLoading = false,
                error = "Connessione assente o server irraggiungibile."
            )
        } catch (e: HttpException) {
            uiState = uiState.copy(
                isLoading = false,
                error = "Errore HTTP del server: ${e.code()}"
            )
        }
    }
}
```

**4. Dal mondo reale**
In produzione si applica spesso la tecnica dell'**Exponential Backoff**: in caso di `IOException`, la coroutine effettua 2 o 3 tentativi automatici a intervalli crescenti prima di restituire lo stato di errore all'utente.

**5. Collegamenti**
* **Lezione 18 – Slide 10**: Codici di risposta HTTP (`2xx`, `4xx`, `5xx`) e loro significato.
* **Lezione 14 – Gestione delle eccezioni**: Uso del blocco `try-catch` all'interno di `viewModelScope.launch`.

**6. Da ricordare per l'esame**
* **Retrofit solleva una `HttpException` per tutti i codici di risposta diversi da 2xx**.
* **I problemi di connettività, timeout o server spento sollevano un'eccezione di tipo `IOException`**.
* **Il blocco `try-catch` nelle coroutine previene il crash dell'app convertendo le eccezioni in stato visivo**.

**Domanda di verifica:**
*Qual è la differenza tra un'eccezione IOException ed una HttpException in Retrofit?*

Risposta:
*IOException indica un fallimento di connettività prima di raggiungere il server (nessuna rete, timeout). HttpException indica invece che il server è stato raggiunto ma ha restituito un codice di errore HTTP (famiglie 4xx o 5xx).*

---

### Slide 21 – La schermata: un ramo per ogni situazione (The screen: one branch for each situation)

**1. Traduzione**
**La schermata: un ramo per ogni situazione**
```kotlin
@Composable
fun EmployeesScreen(
    state: EmployeesUiState,
    onRetry: () -> Unit,
    modifier: Modifier = Modifier
) {
    Box(modifier.fillMaxSize(), contentAlignment = Alignment.Center) {
        when {
            state.isLoading -> CircularProgressIndicator()
            state.error != null -> Column(horizontalAlignment = Alignment.CenterHorizontally) {
                Text(state.error)
                Button(onClick = onRetry) { Text("Riprova") }
            }
            else -> LazyColumn(Modifier.fillMaxSize()) {
                items(state.employees) { employee ->
                    Text("${employee.name} ${employee.surname} (${employee.age})", Modifier.padding(16.dp))
                }
            }
        }
    }
}
```

**2. Spiegazione del professore**
La composable `EmployeesScreen` è completamente **stateless**: riceve lo stato `state` dall'esterno ed emette eventi tramite la callback `onRetry`.

L'istruzione `when` valuta le tre condizioni dello stato:
1. `state.isLoading`: mostra il `CircularProgressIndicator`.
2. `state.error != null`: mostra il messaggio di errore ed il pulsante "Riprova".
3. `else`: mostra la `LazyColumn` con l'elenco delle entità scaricate.

Questo pattern (State Hoisting) consente di testare visivamente la UI in Android Studio mediante le `@Preview` senza avviare il server backend.

**3. Esempio pratico**
```kotlin
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.lazy.LazyColumn
import androidx.compose.foundation.lazy.items
import androidx.compose.material3.Button
import androidx.compose.material3.CircularProgressIndicator
import androidx.compose.material3.Text
import androidx.compose.runtime.Composable
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.tooling.preview.Preview
import androidx.compose.ui.unit.dp

@Composable
fun EmployeesScreen(
    state: EmployeesUiState,
    onRetry: () -> Unit,
    modifier: Modifier = Modifier
) {
    Box(modifier = modifier.fillMaxSize(), contentAlignment = Alignment.Center) {
        when {
            state.isLoading -> CircularProgressIndicator()
            state.error != null -> {
                Column(horizontalAlignment = Alignment.CenterHorizontally) {
                    Text(text = state.error)
                    Spacer(modifier = Modifier.height(8.dp))
                    Button(onClick = onRetry) { Text("Riprova") }
                }
            }
            else -> {
                LazyColumn(modifier = Modifier.fillMaxSize()) {
                    items(state.employees) { employee ->
                        Text(
                            text = "${employee.name} ${employee.surname} (${employee.age})",
                            modifier = Modifier.padding(16.dp)
                        )
                    }
                }
            }
        }
    }
}

@Preview(showBackground = true)
@Composable
fun EmployeesScreenErrorPreview() {
    EmployeesScreen(
        state = EmployeesUiState(error = "Connessione assente"),
        onRetry = {}
    )
}
```

**4. Dal mondo reale**
L'uso di `LazyColumn` è fondamentale per la resa di elenchi estesi. A differenza di una `Column` standard, `LazyColumn` ricicla le composabili man mano che escono dallo schermo, garantendo uno scroll fluido a 60 fps.

**5. Collegamenti**
* **Lezione 11 – Layouts in Compose**: Utilizzo dei contenitori `Box`, `Column` e `LazyColumn`.
* **Lezione 16 – State Hoisting**: Separazione tra componenti con stato (*Stateful*) e componenti di visualizzazione pura (*Stateless*).

**6. Da ricordare per l'esame**
* **Le composabili di schermata devono essere stateless (ricevono lo stato ed emettono eventi via callback)**.
* **L'istruzione `when` gestisce la resa visiva dei rami di caricamento, errore e successo (`LazyColumn`)**.

**Domanda di verifica:**
*Qual è il vantaggio pratico di mantenere la composable EmployeesScreen priva di stato interno (stateless)?*

Risposta:
*Consente di separare la grafica dalla logica aziendale e rende la vista facilmente testabile con le @Preview di Android Studio per qualsiasi combinazione di stato (loading, errore o dati) senza dipendere dal server.*

---

### Slide 22 – Assemblaggio e risoluzione dei problemi (Wiring everything together & Troubleshooting)

**1. Traduzione**
**Collegare tutto insieme**
```kotlin
class MainActivity : ComponentActivity() {
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        val repo = EmployeeRepository(Network.employeeService)
        setContent {
            EmployeesTheme {
                val vm: EmployeesViewModel = viewModel(
                    factory = viewModelFactory { initializer { EmployeesViewModel(repo) } }
                )
                Scaffold { innerPadding ->
                    EmployeesScreen(
                        state = vm.uiState,
                        onRetry = { vm.load() },
                        modifier = Modifier.padding(innerPadding)
                    )
                }
            }
        }
    }
}
```
* **Le dipendenze vengono create all'esterno e iniettate verso l'interno**: `Network` -> `repository` -> `ViewModel`. Esegui l'app con `server.py` avviato.

**Tabella di Troubleshooting nel Logcat**
| **Messaggio in Logcat** | **Causa** | **Soluzione** |
| :--- | :--- | :--- |
| `Permission denied (missing INTERNET permission?)` | Manca `INTERNET` nel manifest | Aggiungi il tag `<uses-permission>` |
| `CLEARTEXT communication to 10.0.2.2 not permitted` | L'HTTP in chiaro è bloccato | Imposta `android:usesCleartextTraffic="true"` |
| `Failed to connect to /10.0.2.2:5000` | Server spento o porta errata | Avvia `server.py` e verifica la porta |
| `baseUrl must end in /` | `BASE_URL` privo di barra finale | Aggiungi "/" al valore di `BASE_URL` |
| Errore HTTP 404 | Percorso errato nella rotta | Confronta l'annotazione `@GET` con la rotta del server |
| `JsonDataException: Required value … missing` | Nomi chiavi JSON difformi | Allinea le proprietà o usa `@Json` |

⚠️ Nota di aggiornamento: Con l'Android SDK 36 e successivi, l'accesso alla rete locale dal dispositivo può richiedere permessi aggiuntivi (`ACCESS_LOCAL_NETWORK`).

**2. Spiegazione del professore**
In questa slide finale completiamo la catena dell'applicazione all'interno della `MainActivity`. 
La sintassi `viewModel(factory = ...)` applica la **Manual Dependency Injection**. Poiché `EmployeesViewModel` richiede un `EmployeeRepository` nel costruttore, occorre fornire una `viewModelFactory` che spieghi al sistema come istanziare il ViewModel.

La seconda parte della slide è una guida alla risoluzione dei problemi basata sull'analisi del **Logcat** di Android Studio. Quando la comunicazione di rete non funziona, la lettura del messaggio di errore nel Logcat consente di identificare immediatamente la causa (permessi mancanti, HTTP in chiaro bloccato, URL privo di barra finale o discrepanze nel JSON).

**3. Esempio pratico**
```kotlin
import android.os.Bundle
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.compose.foundation.layout.padding
import androidx.compose.material3.Scaffold
import androidx.compose.ui.Modifier
import androidx.lifecycle.viewmodel.compose.viewModel
import androidx.lifecycle.viewmodel.viewModelFactory
import androidx.lifecycle.viewmodel.initializer

class MainActivity : ComponentActivity() {
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        
        // 1. Istanziazione delle dipendenze di livello Data
        val service = Network.employeeService
        val repository = EmployeeRepository(service)

        setContent {
            // 2. Istanziazione del ViewModel con Factory
            val vm: EmployeesViewModel = viewModel(
                factory = viewModelFactory {
                    initializer {
                        EmployeesViewModel(repository)
                    }
                }
            )

            // 3. Render della schermata
            Scaffold { innerPadding ->
                EmployeesScreen(
                    state = vm.uiState,
                    onRetry = { vm.load() },
                    modifier = Modifier.padding(innerPadding)
                )
            }
        }
    }
}
```

**4. Dal mondo reale**
Saper diagnosticare i log di errore nel Logcat è fondamentale nello sviluppo Android. Un errore di tipo `JsonDataException` segnala solitamente che una chiave nel payload JSON inviato dal backend è stata modificata o rinominata senza aggiornare la `data class` nell'app mobile.

**5. Collegamenti**
* **Lezione 16 – ViewModelFactory**: Utilizzo delle factory per l'iniezione delle dipendenze nei ViewModel.
* **Lezione 18 – Slide 14 & 17**: Soluzioni ai problemi comuni relativi a `INTERNET`, `usesCleartextTraffic` e `BASE_URL`.

**6. Da ricordare per l'esame**
* **Per istanziare un ViewModel con parametri nel costruttore è necessario utilizzare una `viewModelFactory`**.
* **Le dipendenze si creano nell'Activity e si iniettano verso l'interno: Network Service -> Repository -> ViewModel -> UI**.
* **Il Logcat è lo strumento primario per diagnosticare blocchi di rete, errori di configurazione del Manifest e discrepanze di parsing JSON**.

**Domanda di verifica:**
*Perché la funzione viewModel() necessita di un parametro factory quando il ViewModel accetta un Repository nel costruttore?*

Risposta:
*Perché il sistema Android non è in grado di istanziare autonomamente ViewModel con costruttori con parametri; la factory fornisce la ricetta per creare correttamente l'istanza del ViewModel passando le dipendenze richieste.* 

Come docente del corso, ci tengo a chiarire prima di tutto un dettaglio importante sulla struttura dei materiali: la **Lezione 18 (PMA - Lecture 18 - Permissions & Networking)** contenuta nelle slide del corso si compone in totale di **22 slide principali**, seguite da 3 schede riassuntive di chiusura (con tabelle di sintesi su REST API, troubleshooting e consigli tecnici sull'SDK). Nelle risposte precedenti abbiamo già sviscerato nel dettaglio la parte teorica e di codice dalla slide 1 alla slide 22.

---

### Slide 23 – Esempi di richieste con API REST (Example of requests with REST API)

**1. Traduzione**
**Esempio di richieste con API REST**
* `https://dummy.restapiexample.com/`

| # | Rotta (*Route*) | Metodo (*Method*) | Tipo (*Type*) | Rotta completa (*Full route*) | Descrizione (*Description*) |
|---|---|---|---|---|---|
| 1 | `/employee` | `GET` | JSON | `https://dummy.restapiexample.com/api/v1/employees` | Ottiene tutti i dati dei dipendenti |
| 2 | `/employee/{id}` | `GET` | JSON | `https://dummy.restapiexample.com/api/v1/employee/1` | Ottiene i dati di un singolo dipendente |
| 3 | `/create` | `POST` | JSON | `https://dummy.restapiexample.com/api/v1/create` | Crea un nuovo record nel database |
| 4 | `/update/{id}` | `PUT` | JSON | `https://dummy.restapiexample.com/api/v1/update/21` | Aggiorna un record dipendente |
| 5 | `/delete/{id}` | `DELETE` | JSON | `https://dummy.restapiexample.com/api/v1/delete/2` | Elimina un record dipendente |

---

**2. Spiegazione del professore**
Questa slide mostra un esempio reale di API pubblica utilizzata comunemente per esercitarsi nelle chiamate di rete. Riepiloga perfettamente le convenzioni del pattern **REST**:
1. `GET /employees`: recupero di un'intera collezione (array JSON).
2. `GET /employee/{id}`: recupero di un singolo elemento tramite il parametro di percorso (*path parameter*).
3. `POST /create`: creazione di un'entità inviando i campi nel body della richiesta.
4. `PUT /update/{id}`: modifica completa o parziale delle informazioni dell'entità specificata.
5. `DELETE /delete/{id}`: rimozione della risorsa dal database remoto.

Tutte queste rotte restituiscono risposte formattate in JSON e richiedono la corretta modellazione delle data class corrispondenti sul client Android.

---

**3. Esempio pratico**
Interfaccia Retrofit completa per mappare tutti e 5 gli endpoint descritti nella slide:

```kotlin
import retrofit2.http.GET
import retrofit2.http.POST
import retrofit2.http.PUT
import retrofit2.http.DELETE
import retrofit2.http.Path
import retrofit2.http.Body

interface DummyEmployeeApi {
    @GET("api/v1/employees")
    suspend fun getEmployees(): List<Employee>

    @GET("api/v1/employee/{id}")
    suspend fun getEmployeeById(@Path("id") id: Int): Employee

    @POST("api/v1/create")
    suspend fun createEmployee(@Body newEmployee: NewEmployee): Employee

    @PUT("api/v1/update/{id}")
    suspend fun updateEmployee(
        @Path("id") id: Int,
        @Body updatedData: NewEmployee
    ): Employee

    @DELETE("api/v1/delete/{id}")
    suspend fun deleteEmployee(@Path("id") id: Int): Unit
}
```

---

**4. Dal mondo reale**
Servizi esterni pubblici di test (come `dummy.restapiexample.com` o `jsonplaceholder.typicode.com`) sono strumenti preziosissimi durante le prime fasi di sviluppo. Permettono di testare la logica di deserializzazione Moshi e la gestione dell'UI in Jetpack Compose prima ancora che il team backend completi le API proprietarie.

---

**5. Collegamenti**
* **Lezione 18 – Slide 9**: Definizione teorica dei metodi HTTP (`GET`, `POST`, `PUT`, `DELETE`) e delle rotte RESTful.
* **Lezione 18 – Slide 16**: Annotazioni Retrofit `@GET`, `@POST`, `@Path`, `@Body`.

---

**6. Da ricordare per l'esame**
* **Gli endpoint RESTful usano URL al plurale per le collezioni e aggiungono l'ID nel path per accedere, modificare o eliminare risorse specifiche**.
* **`GET` legge, `POST` crea, `PUT` aggiorna, `DELETE` rimuove**.

**Domanda di verifica:**
*Quale annotazione Retrofit si utilizza per mappare l'endpoint `/update/{id}` per inviare le modifiche nel body?*

Risposta:
*Si usano l'annotazione `@PUT("update/{id}")` sul metodo, `@Path("id")` per l'ID dinamico nell'URL e `@Body` per il payload contenente i dati aggiornati.*

---

### Slide 24 – Tabella di sintesi per il Troubleshooting (When it does not work: message, cause, fix)

**1. Traduzione**
**Quando non funziona: messaggio, causa, soluzione**

| Messaggio in Logcat (*Message in Logcat*) | Causa (*Cause*) | Soluzione (*Fix*) |
|---|---|---|
| `Permission denied (missing INTERNET permission?)` | Manca il permesso `INTERNET` nel manifest | Aggiungilo nel file Manifest |
| `CLEARTEXT communication to 10.0.2.2 not permitted` | L'HTTP in chiaro è bloccato dal sistema | Abilita `android:usesCleartextTraffic="true"` nel manifest |
| `Failed to connect to /10.0.2.2:5000` | Server disattivato o porta errata | Avvia il server (es. `server.py`) e verifica il numero di porta |
| `baseUrl must end in /` | `BASE_URL` privo di barra finale `/` | Aggiungi il carattere `/` in coda all'URL di base |
| Errore del server: `404` nell'app | Il percorso della rotta differisce dal server | Confronta il percorso dell'annotazione `@GET` con la rotta del server |
| `JsonDataException: Required value … missing` | Le chiavi del JSON differiscono dalla data class | Allinea i nomi dei campi o utilizza l'annotazione `@Json` |

* **Metodo:** controlla prima l'URL nel browser del PC. Se il browser funziona e l'app no, il problema risiede sul lato Android.

---

**2. Spiegazione del professore**
Questa slide sintetizza i 6 errori più frequenti che uno sviluppatore Android incontra durante l'integrazione di servizi di rete con Retrofit e Moshi. 
Il consiglio metodologico fondamentale è l'**isolamento del problema**: se l'API risponde correttamente quando interrogata dal browser del PC, la causa dell'errore è certamente configurativa o di codice all'interno dell'app Android (Manifest, IP, parsing JSON o annotazioni Retrofit).

---

**3. Esempio pratico**
Come diagnosticare e intercettare visivamente gli errori di parsing o di rete nel ViewModel:

```kotlin
import androidx.lifecycle.ViewModel
import androidx.lifecycle.viewModelScope
import com.squareup.moshi.JsonDataException
import kotlinx.coroutines.launch
import retrofit2.HttpException
import java.io.IOException

class TroubleshootingDemoViewModel(private val api: DummyEmployeeApi) : ViewModel() {

    fun executeSafeCall() {
        viewModelScope.launch {
            try {
                val data = api.getEmployees()
                // Processa i dati ricevuti
            } catch (e: IOException) {
                // Server spento, connessione assente, IP 10.0.2.2 errato o timeout
                println("Errore di rete / Connessione: ${e.localizedMessage}")
            } catch (e: HttpException) {
                // Errore 404 (URL o rotta errata), 500 (crash server)
                println("Errore HTTP ${e.code()}: ${e.message()}")
            } catch (e: JsonDataException) {
                // Moshi fallisce la conversione tra chiavi JSON e data class Kotlin
                println("Errore di Parsing JSON: ${e.localizedMessage}")
            }
        }
    }
}
```

---

**4. Dal mondo reale**
Saper leggere lo stack trace su Logcat riduce drasticamente i tempi di debugging in azienda. Invece di tirare a indovinare, un'analisi attenta dei log rivela subito se il problema è un'eccezione di sicurezza (`SecurityException`), di connettività (`ConnectException`), di protocollo (`HttpException`) o di struttura dati (`JsonDataException`).

---

**5. Collegamenti**
* **Lezione 18 – Slide 14 & 17**: Dichiarazione dei permessi di rete e configurazione dell'URL di base in Retrofit.
* **Lezione 18 – Slide 20**: Gestione delle eccezioni con `try-catch` all'interno del `viewModelScope`.

---

**6. Da ricordare per l'esame**
* **Se il browser del PC risponde ma l'app fallisce, il bug è localizzato sul client Android**.
* **`JsonDataException` indica una discrepanza tra i nomi/tipi delle chiavi JSON e le proprietà della data class Kotlin**.
* **`baseUrl` in Retrofit deve terminare sempre con la barra `/`**.

**Domanda di verifica:**
*Quale eccezione solleva Moshi quando una chiave JSON non corrisponde ai campi dichiarati nella data class non-nullable di Kotlin?*

Risposta:
*Solleva una `JsonDataException`, segnalando che un valore obbligatorio (non-nullable) è assente o incompatibile nel JSON restituito.*

---

### Slide 25 – Consigli importanti e compatibilità SDK (Important tips & SDK compatibility)

**1. Traduzione**
**Consigli importanti**
* Per effettuare richieste verso un servizio web che non usa HTTPS, aggiungi nel file `AndroidManifest.xml` (all'interno del tag `<application>`):
```xml
android:usesCleartextTraffic="true"
```
* Per utilizzare un servizio web in esecuzione su `localhost`, considera che all'interno dell'emulatore `127.0.0.1` fa riferimento all'emulatore stesso e non alla tua macchina locale.
  * È necessario utilizzare l'IP `10.0.2.2`, che è collegato in ponte (*bridged*) alla tua macchina locale.
* In caso di problemi con `targetSDK=36`, a partire da API 37 il permesso `ACCESS_LOCAL_NETWORK` è considerato pericoloso (*dangerous*).

---

**2. Spiegazione del professore**
La slide conclusiva sintetizza le due regole auree per il networking locale su Android e aggiunge un avviso di aggiornamento per le versioni più recenti del sistema operativo:
1. `android:usesCleartextTraffic="true"` sblocca le chiamate HTTP non cifrate in fase di sviluppo.
2. `10.0.2.2` è l'indirizzo di loopback speciale dell'emulatore Android verso la macchina dello sviluppatore.

⚠️ **Nota di aggiornamento:** Nelle versioni più recenti di Android (API level 36/37 e successive), Google sta introducendo ulteriori restrizioni sulla sicurezza di rete locale: la scansione e l'accesso alle risorse presenti sulla rete locale Wi-Fi (LAN) potrebbero richiedere un permesso specifico di runtime chiamato `ACCESS_LOCAL_NETWORK`.

---

**3. Esempio pratico**
Riepilogo finale del file `AndroidManifest.xml` con le impostazioni di rete complete:

```xml
<?xml version="1.0" encoding="utf-8"?>
<manifest xmlns:android="http://schemas.android.com/apk/res/android"
    package="com.example.networkingdemo">

    <!-- Permessi di rete -->
    <uses-permission android:name="android.permission.INTERNET" />
    <uses-permission android:name="android.permission.ACCESS_NETWORK_STATE" />

    <application
        android:allowBackup="true"
        android:label="@string/app_name"
        <!-- Consentito solo in sviluppo per chiamate HTTP locali -->
        android:usesCleartextTraffic="true"
        android:theme="@style/Theme.NetworkingDemo">
        
        <activity
            android:name=".MainActivity"
            android:exported="true">
            <intent-filter>
                <action android:name="android.intent.action.MAIN" />
                <category android:name="android.intent.category.LAUNCHER" />
            </intent-filter>
        </activity>
    </application>
</manifest>
```

---

**4. Dal mondo reale**
In un progetto professionale si mantengono configurazioni di rete separate per l'ambiente di sviluppo (*Debug*) e per quello di produzione (*Release*). Tramite i **Build Flavors** di Gradle, `usesCleartextTraffic` e l'IP `10.0.2.2` vengono abilitati solo nella build di debug, mentre la build di produzione punta esclusivamente a server HTTPS cifrati con certificati SSL validi.

---

**5. Collegamenti**
* **Lezione 10 – Architettura Android e Sandboxing**: Regole di isolamento del traffico di rete.
* **Lezione 18 – Slide 5 & 14**: Dichiarazione dei permessi e configurazione HTTP nel Manifest.

---

**6. Da ricordare per l'esame**
* **`10.0.2.2` è l'IP dell'host PC dall'emulatore; `127.0.0.1` indica l'emulatore stesso**.
* **`android:usesCleartextTraffic="true"` permette l'uso del protocollo HTTP non cifrato**.

**Domanda di verifica:**
*Perché in produzione non si deve lasciare abilitata l'opzione android:usesCleartextTraffic="true"?*

Risposta:
*Perché espone il traffico dati a intercettazioni e attacchi di tipo Man-In-The-Middle (MITM); in produzione si deve utilizzare esclusivamente il protocollo cifrato HTTPS.*
