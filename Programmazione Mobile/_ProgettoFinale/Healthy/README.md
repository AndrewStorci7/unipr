# Progetto finale per il corso "Applicazioni mobili e pervasive"

> Andrea Storci - 348254

##### Link utili

- [**Miro**](https://miro.com/app/board/uXjVEBbxq6c=/): per gestione del workflow

#### Pre-requisiti

Sviluppo di un app Android con **Android Studio** (ambiente di sviluppo), **Kotlin** (linguaggio principale per il frontend) e **Python** (linguaggio usato per il backend).

##### Librerie

- [**Moshi**](https://github.com/square/moshi): libreria Koltin per codificare e convertire un oggetto Kotlin in JSON e viceversa.
- [**Flask**](https://flask.palletsprojects.com/en/stable/): libreria Python per la creazione di un server API RESTful.

##### API

- [**Open Food Facts**](https://openfoodfacts.github.io/documentation/docs/Product-Opener/api/): API che contiene i dati alimentari di moltissimi cibi confezionati e non.

### Requisiti

La lista dei prodotti con i vari valori nutrizionali viene presa dall'API di **Open Food Facts**; il database presenta dati incompleti percio' ci sara' la necessita' di gestirli, evitando di interrompere l'app o di generare bug o blocchi inaspettati, andranno semplicemente gestiti come una condizione di validita'.

Il server backend dara' la possibilita' di registrarsi sull'app cone nome utentem, email e password.

#### Requisiti comuni

| ID | Requisito |
| -- | --------- |
| `RC-01` | L'utente può registrarsi (nome, e-mail, username, password con conferma) e accedere con username e password. </br> I dati inseriti vengono controllati prima dell'invio e ogni errore ha un messaggio chiaro (campi mancanti, password troppo corta, username già in uso, credenziali errate). |
| `RC-02` | L'utente può uscire dal proprio account in qualsiasi momento. |
| `RC-03` | Ogni schermata che attende dati mostra che sta caricando; se qualcosa va storto mostra un messaggio comprensibile e permette di riprovare. </br> Nessun errore (rete assente, servizio non disponibile, dato mancante) chiude l'applicazione. |
| `RC-04` | Il messaggio di errore distingue almeno: servizio non raggiungibile, credenziali o dati non validi, troppe richieste ("riprova tra un minuto"). |
| `RC-05` | Ruotando il telefono l'app resta nella stessa schermata, senza perdere ciò che l'utente stava facendo e senza ripetere operazioni già fatte. |
| `RC-06` | Il tasto Indietro ha sempre un comportamento prevedibile: riporta alla schermata </br> da cui si è arrivati e, dalla schermata principale, chiude l'app. Se l'utente sta per perdere un'operazione in corso, l'app chiede conferma. |
| `RC-07` | Gli importi sono mostrati in euro con due decimali; le calorie in numeri interi; i pesi in grammi. |

#### Requisiti funzionali

| ID | Requisito |
| -- | --------- |
| `RF-01` | L'utente vede il proprio profilo (nome, e-mail) e può impostare e modificare un budget mensile per la spesa alimentare. |
| `RF-02` | La schermata principale mostra la lista della spesa. </br> Per ogni prodotto la lista mostra nome, marca, confezione (per esempio "500 g") e numero di pezzi da comprare. |
| `RF-03` | L'utente può eliminare un prodotto dalla lista. |
| `RF-04` | L'utente aggiunge un prodotto cercandolo su Open Food Facts per nome (almeno 3 caratteri) </br> oppure digitando il codice a barre stampato sulla confezione (8 o 13 cifre). |
| `RF-05` | I risultati mostrano nome, marca e confezione di ogni prodotto; </br> i prodotti senza nome non vengono mostrati. Se il codice a barre non corrisponde a nessun prodotto, l'app lo dice. |
| `RF-06` | Scelto un risultato, l'utente indica il numero di pezzi. |
| `RF-07` | Mentre fa la spesa, l'utente segna un prodotto come preso indicando il prezzo pagato. </br> Il prezzo deve essere un numero maggiore di zero e si può scrivere con la virgola o con il punto. |
| `RF-08` | I prodotti presi restano visibili in fondo alla lista, distinti dagli altri, con il prezzo pagato. |
| `RF-09` | Quando ha finito, l'utente chiude la spesa: vede il riepilogo dei prodotti presi e il totale, e conferma. </br> I prodotti presi escono dalla lista; quelli non presi restano per la volta successiva. </br> Non si può chiudere una spesa senza almeno un prodotto preso. |
| `RF-10` | Lo storico elenca le spese chiuse, dalla più recente: data, numero di prodotti e totale. </br> In cima allo storico l'app mostra quanto si è speso nel mese corrente rispetto al budget (per esempio "Speso a dicembre: 182,40 € su 250,00 €"), </br> evidenziando in rosso il superamento. |
| `RF-11` | Aprendo una spesa chiusa l'utente vede tutti i prodotti acquistati con pezzi e prezzo. |


##### Oggetto JSON id risposta comune

> I campi contrassegnati con `*` sono obbligatori e sempre presenti in qualsiasi risposta.

L'oggetto della risposta di tipo comune da ogni rotta dell'API in caso di stato `2**` sara' strutturata in questo modo:

- `code*`: codice dell'esito, non e' correlato con lo stato della richiesta
- `message*`: testo del messaggio dell'esito della risposta
- `data`: dati della risposta, puo' essere un array, un oggetto o un dato primitivo

###### Esempio

```json
{
    "code": 100,
    "message": "132 utenti estratti correttamente",
    "data": [
        { "id": 1, "name": "Andrea", "surname": "Storci", ... },
        { "id": 2, "name": "Gabriele", "surname": "Storci", ... },
        ...
    ]
}
```

L'oggetto della risposta in caso di errore sara' di questo tipo:
- `code*`: codice che identifica l'errore
- `error*`: messaggio dell'errore

###### Esempio

```json
{
    "code": 100,
    "error": "Dati non presenti"
}
```

