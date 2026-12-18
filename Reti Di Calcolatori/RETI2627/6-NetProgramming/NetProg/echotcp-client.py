
from socket import *
import sys, time
import argparse

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument( "-s", "--server", dest="server", default="localhost", help="nome del server",)
    parser.add_argument( "-p", "--port", dest="port", default=9000, type=int,  help="porta del server",)
    parser.add_argument( "-m",  "--message", dest="message", default="hello", help="messaggio da inviare",)

    args = parser.parse_args()
    print ("OPTIONS  server:", args.server, " - port:", args.port, " - message:", args.message)

    serv_addr = (args.server,args.port)
    s = socket(AF_INET, SOCK_STREAM)

    try:
        # Tenta la connessione al server IPv4
        s.connect(serv_addr)
        print("Connesso al server", serv_addr)

        messaggio = args.message
        print("Invio messaggio:", messaggio)
        s.send(messaggio.encode("utf-8"))

        # Ricezione della risposta dal server
        risposta = s.recv(1500).decode("utf-8", "ignore")
        print("Risposta del server:", risposta)

    except ConnectionRefusedError:
        print(f"[-] Connessione rifiutata {args.port}", file=sys.stderr)
    except Exception as e:
        print(f"[-] Si è verificato un errore: {e}", file=sys.stderr)
    finally:
        s.close()
        print("[*] Socket chiuso.")

if __name__ == "__main__":
    main()
