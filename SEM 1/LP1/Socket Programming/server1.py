import socket
import threading

#DEFINE IP, HEADER, ETC
HEADER = 64
PORT = 5050
IPADDR = socket.gethostbyname(socket.gethostname())
ADDRESS = (IPADDR, PORT)
FORMAT = 'utf-8'
DISCONNECT_MSG = '!DISCONNECT'

#CREATE A SERVER AND BIND SOCKET TO IT
server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
server.bind(ADDRESS)

#FUNCTION CREATE HANDLE CLIENT
def handle_client(conn, addr):
    print(f"[NEW CONNECTION] {addr} connected")
    connected = True
    while(connected):
        msg_len = conn.recv(HEADER).decode(FORMAT)
        if msg_len:
            msg_len = int(msg_len)
            msg = conn.recv(msg_len).decode(FORMAT)
            if msg == DISCONNECT_MSG:
                connected = False
            print(f"[{addr}], [{msg}]")
            conn.send(msg.encode(FORMAT))
    conn.close()

def start():
    # START LISTENING ON BINDED IP & PORT
    server.listen()
    print(f"[LISTENING] server is listening on {IPADDR}")
    while True:
        # CONN IS SOCKET OBJ USED TO COMMUNICATE BACK TO CLIENT, ADDR IS INFO OF CONNECTION
        conn, addr = server.accept()
        # CREATING THREADS FOR EVERY CONNECTED CLIENT, SO THAT OTHER CLIENTS NOT NEED TO WAIT
        thread = threading.Thread(target=handle_client, args=(conn, addr))
        thread.start()
        # PRINTS ACTIVE CONNECTIONS
        print(f"[ACTIVE CONNECTIONS] {threading.active_count()-1}.")

print("Sever starting....")
start()