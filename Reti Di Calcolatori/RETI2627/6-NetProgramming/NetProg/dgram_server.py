import sys, signal, os
import argparse
from socket import *

s = None

# Gestione del  ctrl/C
def sigIntHandler(signum, frame): 
    print ("Server exiting ...")
    if s:
      s.close()
    sys.exit()

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument( "-s", "--server", dest="server", default="0.0.0.0", help="nome del server",)
    parser.add_argument( "-p", "--port", dest="port", default=9000, type=int,  help="porta del server")
    args = parser.parse_args()
    
    print("   port:", args.port, "  server:", args.server)
    serv_addr = (args.server, args.port)
    signal.signal(signal.SIGINT, sigIntHandler)
    s = socket(AF_INET,SOCK_DGRAM)
    
    try:
        s.bind(serv_addr)
        print(f"[*] Server in ascolto su {args.server} alla porta {args.port}...")
        
        while True:
          data,cli_addr = s.recvfrom(1500)
          print ("addr:", cli_addr," data:", data.decode("utf-8"))
          
    except Exception as e:
        print(f"[-] Errore nel server: {e}")
    finally:
        if s:
            s.close()

if __name__ == "__main__":
    main()