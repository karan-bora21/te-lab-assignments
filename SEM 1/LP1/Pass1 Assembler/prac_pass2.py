import re
pattern = re.compile(r'\(\'([A-Z]{,2})\',\s(\d+)\)')

tab = "\t"

class pass2:
    def __init__(self):
        self.ICFile = open("ICFile.txt", "r")
        self.literalTableFile = open("literalTableFile.txt", "r")
        self.symbolTableFile = open("symbolTableFile.txt", "r")
        self.outputFile = open("output.txt", "w")
        self.literalTable = {}
        self.symbolTable = {}
    
    def convertToString(self, string):
        string = str(string)
        if len(string) == 1:
            return "00" + string
        elif len(string) == 2:
            return "0" + string
        else:
            return string
    
    def readSymbolTable(self):
        print("\nSymbol Table:")
        for line in self.symbolTableFile.readlines():
            line = line.strip("\n")
            line = line.split("\t")
            self.symbolTable[int(line[0])] = int(line[2])
            print(line[0], line[2], sep = "\t")
        print("\n")

    def readLiteralTable(self):
        print("\nLiteral Table:")
        for line in self.literalTableFile.readlines():
            line = line.strip("\n")
            line = line.split("\t")
            self.literalTable[int(line[0])] = int(line[2])
            print(line[0], line[1], sep="\t")
        print("\n")
    
    def parseFile(self):
        self.readLiteralTable()
        self.readSymbolTable()

        print("Machine Code")
        print("LC\tOPCODE\tOP1\tOP2")
        for line in self.ICFile.readlines():
            line = line.strip("\n")
            line = line.split("\t")

            find = pattern.search(line[0])

            if find.group(1) == "IS" or find.group(2) == "DL":
                linetoparse = ""
                location = line[-2]

                linetoparse = location + tab

                if(find.group(1) == "IS"):
                    linetoparse += self.convertToString(find.group(2)) + tab

                    if(find.group(2) == "10" or find.group(2) == "9"):
                        find = pattern.search(line[1])
                        key = int(find.group(2))
                        linetoparse += "000" + tab + self.convertToString(self.symbolTable[key]) + "\n"
                    elif find.group(2) == "0":
                        linetoparse += "000" + tab + "000" + "\n"
                    else:
                        find = pattern.search(line[1])
                        linetoparse += self.convertToString(find.group(2)) + tab

                        find = pattern.search(line[2])
                        if find.group(1) == "S":
                            key = int(find.group(2))
                            linetoparse += self.convertToString(self.symbolTable[key]) + "\n"
                        elif find.group(1) == "L":
                            key = int(find.group(2))
                            linetoparse += self.convertToString(self.literalTable[key]) + "\n"
                elif(find.group(1) == "DL"):
                    if find.group(2) == "1":
                        linetoparse += "000" + tab + "000" + "\n"
                        find = pattern.search(line[1])
                        linetoparse += self.convertToString(find.group(2)) + "\n"
                    else:
                        linetoparse += "000" + tab + "000" + tab + "000" + "\n"
            else:
                continue
            print(linetoparse, end="")
            self.outputFile.write(linetoparse)
        self.outputFile.close()
        self.literalTableFile.close()
        self.symbolTableFile.close()

obj = pass2()
obj.parseFile()
