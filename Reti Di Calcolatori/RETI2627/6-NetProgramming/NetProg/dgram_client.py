
from socket import *
import sys
import argparse

def main():
    parser = argparse.ArgumentParser()

    parser.add_argument( "-s", "--server", dest="server", default="localhost", help="nome del server",)
    parser.add_argument( "-p", "--port", dest="port", default=9000, type=int,  help="porta del server",)
    parser.add_argument( "-m",  "--message", dest="message", default="hello", help="messaggio da inviare",)

    args = parser.parse_args()
    print( "ARGS  server:", args.server," - port:", args.port, "- message:", args.message,)
    serv_addr = (args.server,args.port)
    
    try:
      s = socket(AF_INET,SOCK_DGRAM)
      Len = s.sendto(args.message.encode("utf-8"), serv_addr) 
      print ("sent ", Len, " Bytes \n")
    except Exception as e:
        print(f"[-] Errore durante l'invio del pacchetto UDP: {e}", file=sys.stderr)
    finally:
        s.close()

if __name__ == "__main__":
    main()
