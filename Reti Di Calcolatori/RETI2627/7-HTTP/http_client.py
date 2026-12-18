##https://www.digitalocean.com/community/tutorials/python-http-client-request-get-post

import http.client
import argparse

parser = argparse.ArgumentParser()
parser.add_argument('-s', '--server', dest = "server", default = "localhost")
parser.add_argument('-p', '--port',   dest = "port",   default = "80")
parser.add_argument('-u', '--uri',    dest = "uri",    default = "/index.html")

args = parser.parse_args()
print (f"server: {args.server}  - port: {args.port} - uri {args.uri} ")

try:
    # Creazione della connessione
    connection = http.client.HTTPConnection(args.server, args.port)
    # Invio della richiesta GET automatica
    connection.request("GET", args.uri)
    # Ricezione della risposta strutturata dal server
    response = connection.getresponse()
    # Stampa dello stato utilizzando la f-string
    print(f"Status: {response.status} and reason: {response.reason}")
    # Lettura del corpo della risposta, conversione da byte a stringa e stampa
    print(response.read().decode("utf-8")) 
except Exception as e: 
    print(f"[-] Errore durante la richiesta HTTP: {e}", file=sys.stderr) 
finally:
    # Assicura la chiusura della connessione
    connection.close()
