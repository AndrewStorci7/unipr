# Relazione consegna 7: HTTP

> Storci Andrea - 348254

## Configurazione dei container

Per svolgere la consegna ho dovuto impostare la cartella di lavoro all'interno del file `compose.yml`, che non e' altro che il volume condiviso con la macchina locale (client) e il container docker, dove giaciono i file per la consegna; lavorando su Ubuntu 26.04 la mia direcotry e' `/home/andrew/RETI2627/`. Questa sara' la cartella che verra' associata (o collegata) alla cartella `/var/www/html` che e' interna ai container docker.
Il file `compose.yml` prevede di creare due container: un server (`ns7s`) ed un client (`ns7c`), per simulare la richiesta di HTTP da un client al web server.
Il web server viene impostato e aperto sulla porta **81** interna che pero' e' associata alla porta **8171** del nostro PC locale; percio' quando volessimo accedere alle pagine da dentro la rete locale dei container dovremmo fare riferimento all'host `ns7s` e alla porta `81`, mentre se volessimo farlo dalla nostra macchina locale, dovremmo fare riferimento a `localhost` e alla porta `8171`.

Il web server `ns7s` dispone del servizio **nginx** che e' un programma adibito alla distribuzioen di **pagine statiche** (`.html`) o **pagine dimaniche** (`.php`).
Il servizio **nginx** dispone di due cartelle fondamentali, che sono `/etc/nginx/sites-available/*` e `/etc/nginx/sites-enabled/*`, la prima contiene i file di configurazione per i singoli siti disponibili presenti su una macchina, mentre la seconda dispone dei collegamenti ai file di configurazione dei siti che sono realmente attivi.

### Controllo e configurazione `nginx`

Per controllare che la configurazione di **nginx** si puo' far riferimento al file `/etc/nginx/nginx.conf`; questo file contiene le istruzioni per il servizio

| Istruzione | Descrizione |
| ---------- | ----------- |
| `access_log /var/log/nginx/access.log` | Log degli accessi alle singole pagine o file |
| `error_log /var/log/nginx/error.log` | Log degli errori |
| `include /etc/nginx/sites-enabled/*` | Carica i file di configurazione dei siti abilitati |

Invece, la configurazione del server di default e' possibile consultarla dal file presente in `/etc/nginx/sites-available/default`

| Istruzione | Descrizione |
| ---------- | ----------- |
| `listen 80 default_server` | Imposta la porta 80 come porta d'ascolto |
| `root /var/www/html` | Imposta la cartella come directory principale dove del sito |

Per motivi di sicurezza, bisogna modificare i permessi sia in lettura che scrittura che di esecuzione della cartella `/var/www/html` all'utente `www-data` (che e' l'utente creato da nginx), in modo che sia solamente lui a poter accedere ai dati. Per cmabiare i permessi eseguiamo:

```
chgrp -R www-data /var/www/html
chmod -R g+rx-w,o-rwx /var/www/html
```

con il primo comando stiamo assegnando il grupoo www-data alla cartella /var/www/html, mentre con il secondo stiamo dando i permessi di lettura ed esecuzione al gruppo appena associato (`www-data`) e stiamo togliendo a tutti gli altri la possibilita' di scrivere, leggere ed eseguire

## Attivazione del virtual host

Il file di configurazione utilizzato per questa consegna contiene queste istruzioni:

```
server {
        listen 81;
        server_name vh1; 
        root /var/www/html/7-HTTP/vh1/; 

        location ~ \.php$ {
                include snippets/fastcgi-php.conf;
                fastcgi_pass  unix:/var/run/php/php8.3-fpm.sock;
	    }
}
```

Le varie istruzioni hanno i seguenti singificati:
- `listen 81`: mette in ascolto il server sulla porta 81
- `server_name vh1`: assegna al server il nome `vh1`
- `root /var/...`: assegna la directory del sito
- `location ~ \.php$ ...`: configura il collegamento per far compilare i file `.php` ad un comnpilatore esterno che restituisce i file `.html`

Questo file per poterlo rendere disponibile e visibile, va inserito all'interno della cartella `/etc/nginx/sites-available` per poi fargli un collegamento simbolico (`ln -s`) nella cartella `/etc/nginx/sites-enabled/`.
Una volta fatto cio' e' necessario riavviare il servizio nginx (`service nginx reload`)

Con il comando `netstat -tupan` si puo' veriricare se la porta 81 e' stat aperta correttamente.

## Chiamata HTTP lato client

Dal container `ns7c` (client) con il comando `curl http://ns7s:81/test.html` e' possibile verificare se la pagiona di test e' visibile. Questo e' quello che mi ha restituito:

```html
<h1> VirtualHost 1 </h1>
<h2> Andrea Storci - 348254 </h2>
 file test.html
```

Per la consegna viene dato a disposizione anche il fiel python `http_clietn.py`, che ha la stessa funzionalita' di `curl` ma con opzione ridotte.
Quello che fa il file e' aprire una connessione **TCP** (utilizza questo protocollo perche' viene usata la versione 1.1 di HTTP, se fosse la piu' recente verrebbe utilizzato il protocollo **UDP**), invia una richiesta di tipo `GET` per la pagina impostata nell'argomento `-u` e salva la risposta in una variabile, infine chiude la connessione.

Un esempio di chiamata che ho fatto e' stata:

```
python3 /var/www/html/7-HTTP/http_client.py -s ns7s -p 81 /u /test.html
```

e mi ha restituito:

```html
server: ns7s  - port: 81 - uri /test.html 
Status: 200 and reason: OK
<h1> VirtualHost 1 </h1>
<h2> Andrea Storci - 348254 </h2>
 file test.html

```

Per visualizzare gli altri file dinamici (i file `.php`) che ho inserito all'interno della cartella `php` ho eseguito i comandi:

```
python3 http_client.py -s ns7s -p 81 -u /php/ls.php
```

e mi ha resituito:

```
server: ns7s  - port: 81 - uri /php/ls.php 
Status: 200 and reason: OK
<pre>cookie.php
ls.php
phpinfo.php
superglob.php
</pre>
```

Per poter visualizzare meglio le altre pagine php, dato che hanno molti piu' dait formattati e stilizzati con tag html, li ho visualizzati tramite il browser del mio PC fisico; con l'url `http://localhost:8171/php/phpinfo.php`

![Immagine di phpinfo vista dal browser](phpinfo.png)

Immagine delle altre pagine php visualizzate da browser:

![Immagine di superglob.php vista dal browser](superglob.png)
![Immagine di superglob.php vista dal browser](cookie.png)


