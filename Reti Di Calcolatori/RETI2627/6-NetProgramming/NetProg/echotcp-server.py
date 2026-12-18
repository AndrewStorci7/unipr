from threading import Thread
from socket import *
import sys,signal
import argparse

s= None

# Gestione del ctrl/C
def sigIntHandler(signum, frame):
    print("\nServer exiting...")
    if s:
        try:
            s.close()
        except Exception:
            pass
    sys.exit(0)

def ascolto(s2, client_addr):
    try:
        print(f"[*] Connessione dal client {client_addr}", file=sys.stderr)
        data = s2.recv(1500).decode("utf-8")  # buffer=1500 byte

        if data:
            print(f"[<] Ricevuto: {data}", file=sys.stderr)
            answer = data
            s2.send(answer.encode("utf-8"))
            print(f"[>] Inviato: {answer}", file=sys.stderr)
        else:
            print(f"[*] Il client {client_addr} ha chiuso la connessione",file=sys.stderr,)

    except Exception as e:
        print(f"[-] Errore durante la gestione del client {client_addr}: {e}",file=sys.stderr,)
    finally:
        s2.close()
        print(f"[*] Connessione con {client_addr} chiusa.", file=sys.stderr)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument( "-s", "--server", dest="server", default="0.0.0.0", help="nome del server",)
    parser.add_argument( "-p", "--port", dest="port", default=9000, type=int,help="porta del server",)

    args = parser.parse_args()
    print ("OPTIONS  server:", args.server, " - port:", args.port)

    serv_addr = (args.server,args.port)
    s = socket(AF_INET,SOCK_STREAM)
    signal.signal(signal.SIGINT, sigIntHandler) 
 
    print ('starting up on port ',serv_addr, file = sys.stderr)
    s.bind(serv_addr)

    # Listen for incoming connections
    s.listen(1)
    print ('in attesa di una connessione', file = sys.stderr)
 
    while True:
        try:
            s2, cli_addr = s.accept()
            # daemon=True: il thread si chiude se il main program muore
            ric = Thread(target=ascolto, args=(s2, cli_addr), daemon=True)
            ric.start()
        except TimeoutError:
            # Il timeout è scaduto senza connessioni, il ciclo ricomincia
            # Questo permette di catturare il segnale SIGINT (Ctrl+C)
            continue
        except Exception as e:
            # Gestisce la chiusura del socket principale indotta da Ctrl+C
            break

    if s:
      s.close()

if __name__ == "__main__":
    main()