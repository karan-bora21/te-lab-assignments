import re
parameter = re.compile(r'\(\'([A-Z]{,2})\',\s(\d+)\)')

tab = "\t"
end = "\n"

class pass2:
    def __init__(self):
        self.ICFile = open("IC.txt", "r")
        self.symTabFile = open("SymTab.txt", "r")
        self.litTabFile = open("LitTab.txt", "r")
        self.outputFile = open("output.txt", "w")
        self.symTab = {}
        self.litTab = {}

    def readSymTab(self):
        count = 0
        for line in self.symTabFile.readlines():
            line = line.strip("\n")
            line = line.split("\t")
            self.symTab[count] = int(line[1])
            count += 1
    
    def readLitTab(self):
        for line in self.litTabFile.readlines():
            line = line.strip("\n")
            line = line.split("\t")
            self.litTab[int(line[0])] = int(line[2])
        print(self.litTab)
    
    def convertToString(self, string):
        string = str(string)
        if len(string) == 1:
            return "00"+string
        elif len(string) == 2:
            return "0"+string
        elif len(string) == 3:
            return string
    
    def parseFile(self):
        self.readSymTab()
        self.readLitTab()
        for line in self.ICFile.readlines():
            line = line.strip("\n")
            line = line.split("\t")
            find = parameter.search(line[0])
            if find.group(1) == "IS" or find.group(1) == "DL":
                parsetoline = ""
                loc = line[-2]
                parsetoline += loc + tab

                if find.group(1) == "IS":
                    pos = find.group(2)
                    parsetoline += self.convertToString(pos) + tab

                    if find.group(2) == "0":
                        parsetoline += "000" + tab + "000" + end
                    else:
                        find = parameter.search(line[1])
                        parsetoline += self.convertToString(find.group(2)) + tab

                        find = parameter.search(line[2])
                        if find.group(1) == "S":
                            idx = self.symTab[int(find.group(2))]
                            parsetoline += str(idx) + end
                        else:
                            idx = self.litTab[int(find.group(2))]
                            parsetoline += str(idx) + end
                
                else:
                    if find.group(2) == "1":
                        parsetoline += "000" + tab + "000" + tab 
                        find = parameter.search(line[1])
                        parsetoline += self.convertToString(find.group(2)) + end
                    else:
                        parsetoline += "000" + tab + "000" + tab + "000" +end
            else:
                continue
            print(parsetoline)
            self.outputFile.write(parsetoline)
            
        self.symTabFile.close()
        self.litTabFile.close()
        self.outputFile.close()


obj = pass2()
obj.parseFile()