import socket

HEADER = 64
PORT = 5050
IPADDR = '192.168.0.100'
ADDR = (IPADDR, PORT)
FORMAT = 'utf-8'
DISCONNECT_MSG = '!Disconnect'

client = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
client.connect(ADDR)

def send(msg):
    message = msg.encode(FORMAT)
    msg_leng = len(message)
    send_leng = str(msg_leng).encode(FORMAT)
    send_leng += b' '*(HEADER - len(send_leng))
    client.send(send_leng)
    client.send(message)
    response = client.recv(HEADER).decode(FORMAT)
    print(response)

send("!DISCONNECT")


