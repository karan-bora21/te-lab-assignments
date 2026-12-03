import xmlrpc.client

proxy = xmlrpc.client.ServerProxy("http://localhost:8000/")

while(True):
    c = int(input("1) Factorial \n2) Square of a number \n3) Exit \nEnter your choice:"))

    if(c == 1):
        a = int(input("Enter a number"))
        print("Factorial of",a,"is:", str(proxy.factorial_rpc(a)))
    elif(c == 2):
        b = int(input("Enter a number"))
        print("Square of ", b, " is:", str(proxy.square_rpc(b)))
    elif(c == 3):
        break
