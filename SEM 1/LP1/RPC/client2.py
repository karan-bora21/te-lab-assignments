import xmlrpc.client

proxy = xmlrpc.client.ServerProxy("http://localhost:8000/")

while(True):
    print("MENU")
    print("Press 1 for Factorial")
    print("Press 2 for Square")
    print("Press 3 to exit")
    c = int(input("Enter your choice:"))

    if(c == 1):
        a = int(input("Enter a number"))
        b = proxy.factorial_rpc(a)
        print("Factorial of ", a, " is ", str(b))
    elif(c == 2):
        a = int(input("Enter a number"))
        b = proxy.square_rpc(a)
        print("Square of ", a, " is ", str(b))
    elif(c == 3):
        print("THANK YOU")
        break
    else: 
        print("Enter a valid choice")
        break