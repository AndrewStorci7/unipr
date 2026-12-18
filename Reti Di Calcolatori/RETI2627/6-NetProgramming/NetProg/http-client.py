
import sys, signal, os
import select
import argparse
from socket import *


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument( "-s", "--server", dest="server", default="localhost", help="nome del server",)
    parser.add_argument( "-p", "--port", dest="port", default=80, type=int,  help="porta del server",)
    parser.add_argument( "-u",  "--uri", dest="uri", default="/test.html", help="URI",)
    parser.add_argument( "-n",  "--agent", dest="agent", default="Cognome", help="User-Agent",)
    args = parser.parse_args()

    serv_addr = (args.server,args.port)
    s = socket(AF_INET, SOCK_STREAM)
    try:
      print(f"[*] Connessione IPv4 in corso a {args.server}:{args.port}...")
      s.connect(serv_addr)
      
      tosend = "GET " + args.uri + " HTTP/1.0\r\n"
      tosend = tosend + "Host: " + args.server + "\r\n"
      tosend = tosend + "User-Agent: http-client-" + args.agent + "\r\n\r\n"

      print (tosend)
      s.send(tosend.encode("utf-8"))

      response=s.recv(4096).decode("utf-8")
      print (response)

    except Exception as e:
        print(f"[-] Errore di connessione o trasmissione: {e}", file=sys.stderr)
    finally:
        s.close()
        
if __name__ == "__main__":
    main()
