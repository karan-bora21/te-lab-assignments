import re
default = re.compile(r'&?(\w+)(=)?(\w+)?')
parameter = re.compile(r'\(P,(\d+)\)')
tab = "\t"
end = "\n"

class macroPass2:
    def __init__(self):
        self.macroNameTable = {}
        self.macroDefTable = []
        self.paraNameTable = {}
        self.keyParaNameTable = {}
        self.ICFile = open("IC.txt", "r")
        self.macroNameTableFile = open("macroNameTable.txt", "r")
        self.macroDefTableFile = open("macroDefTable.txt", "r")
        self.paraNameTableFile = open("paraNameTable.txt", "r")
        self.keyParaNameTableFile = open("keyParaNameTable.txt", "r")
        self.outputFile = open("output.txt", "w")
        self.output = []
    
    def readMacroNameTable(self):
        for line in self.macroNameTableFile.readlines():
            line = line.strip("\n")
            line = line.split("\t")
            self.macroNameTable[line[0]] = line[1:]
        # print(self.macroNameTable)

    def readMacroDefTable(self):
        for line in self.macroDefTableFile.readlines():
            line = line.strip("\n")
            line = line.split("\t")
            self.macroDefTable.append(line[:-1])
        # print(self.macroDefTable)

    def readParaNameTable(self):
        for line in self.paraNameTableFile.readlines():
            line = line.strip("\n")
            line = line.split("\t")
            self.paraNameTable[line[0]] = line[1:]
        # print(self.paraNameTable)

    def readKeyParaNameTable(self):
        lines = self.keyParaNameTableFile.readlines()
        for key, value in self.macroNameTable.items():
            macroName = key
            kpdtp = int(value[3])
            keyCount = int(value[1])
            self.keyParaNameTable[macroName] = {}
            for i in range(kpdtp, keyCount+kpdtp):
                line = lines[i-1]
                line = line.strip("\n").split("\t")
                self.keyParaNameTable[macroName][line[0]] = line[1]
        # print(self.keyParaNameTable)

    def createAPTAB(self, macroName):
        APTAB = []
        APTAB.append(self.paraNameTable[macroName])
        APTAB.append([])
        keyParaDict = self.keyParaNameTable[macroName]
        for para in APTAB[0]:
            if para in keyParaDict:
                if keyParaDict[para]  == "----":
                    APTAB[1].append(None)
                else:
                    APTAB[1].append(keyParaDict[para])
            else:
                APTAB[1].append(None)
        return APTAB
    
    def printAPTAB(self, APTAB):
        for i in range(len(APTAB[0])):
            print(i, APTAB[1][i], sep="\t")
    
    def tupleToPara(self, line:list, APTAB:list) -> list:
        result = []
        for part in line:
            find = parameter.search(part)
            if find == None:
                result.append(part)
            else:
                idx = int(find.group(1)) - 1
                result.append(APTAB[1][idx])
        return result
    
    def parseFile(self):
        for line in self.ICFile.readlines():
            line = line.strip("\n")
            line = line.split("\t")

            part_1 = line[0]

            if part_1 not in self.macroNameTable:
                self.output.append(line)
            else:
                part_2 = line[1].split(", ")
                APTAB = self.createAPTAB(part_1)
                for para in range(len(part_2)):
                    find = default.search(part_2[para])

                    if find.group(2) == None:
                        APTAB[1][para] = find.group(1)
                    else:
                        idx = APTAB[0].index(find.group(1))
                        APTAB[1][idx] = find.group(3)
                mdtp = int(self.macroNameTable[part_1][2])
                # print(line)
                # self.printAPTAB(APTAB)
                for macroDefLine in self.macroDefTable[mdtp:]:
                    if macroDefLine == "MEND":
                        break
                    else:
                        print(macroDefLine)
                        self.output.append(self.tupleToPara(macroDefLine, APTAB))
                        print(*self.tupleToPara(macroDefLine, APTAB), sep="\t")
        self.writeOutputFile()
        self.macroDefTableFile.close()
        self.macroNameTableFile.close()
        self.paraNameTableFile.close()
        self.keyParaNameTableFile.close()
        
    def writeOutputFile(self):
        for value in self.output:
            line = ""
            for i in range(len(value)):
                line += str(value[i]) + tab
            line += end
            self.outputFile.write(line)
        self.outputFile.close()


        

obj = macroPass2()
obj.readMacroNameTable()
obj.readMacroDefTable()
obj.readParaNameTable()
obj.readKeyParaNameTable()
obj.parseFile()