import re
default = re.compile(r'&?(\w+)(=)?(\w+)?')
parameter = re.compile(r'\(P,\s(\d+)\)')


class macroPass2:
    def __init__(self):
        self.macroNameTable = {}
        self.macroDefTable = []
        self.paraNameTable = {}
        self.keyParaNameDefTable = {}
        self.ICFile = open("ICFile.txt", "r")
        self.macroNameTableFile = open("macroNameTable.txt", "r")
        self.macroDefTableFile = open("macroDefTable.txt", "r")
        self.paraNameTableFile = open("paraNameTable.txt", "r")
        self.keyParaNameDefTableFile = open("keywordParaDefTable.txt", "r")
        self.outputFile = open("output.txt", "w")
        self.output = []

    def readMacroDefTable(self):
        self.macroDefTable.append([])
        for line in self.macroDefTableFile.readlines():
            line = line.strip("\n")
            line = line.split("\t")
            self.macroDefTable.append(line[:-1])

    def readMacroNameTable(self):
        skipFirstLine = False
        for line in self.macroNameTableFile.readlines():
            line = line.strip("\n")
            line = line.split("\t")
            if skipFirstLine == False:
                skipFirstLine = True
            else:
                self.macroNameTable[line[0]] = line[1:]
    
    def readKeyParaNameTable(self):
        lines = self.keyParaNameDefTableFile.readlines()
        for macroname, value in self.macroNameTable.items():
            numOfKeywordParam = int(value[1])
            kpdtp = int(value[3])
            self.keyParaNameDefTable[macroname] = {}
            for i in range(kpdtp, numOfKeywordParam+kpdtp):
                line = lines[i-1].strip("\n").split("\t")
                self.keyParaNameDefTable[macroname][line[0]] = line[1]
    
    def readParaNameTable(self):
        for line in self.paraNameTableFile.readlines():
            line = line.strip("\n")
            line = line.split("\t")
            self.paraNameTable[line[0]] = line[1:]
    
    def createAPTAB(self, macroName):
        APTAB = []
        APTAB.append(self.paraNameTable[macroName])
        keywordParaDict = self.keyParaNameDefTable[macroName]
        APTAB.append([])
        for para in APTAB[0]:
            if para in keywordParaDict:
                if keywordParaDict[para] == "----":
                    APTAB[1].append(None)
                else:
                    APTAB[1].append(keywordParaDict[para])
            else:
                APTAB[1].append(None)
        return APTAB

    def printAPTAB(self, APTAB):
        print("APTAB:")
        for i in range(len(APTAB[1])):
            print(i+1, APTAB[1][i], sep = "\t")
        print()

    def tupleToPara(self, line:list, APTAB:list) -> list:
        result = []
        for part in line:
            find = parameter.search(part)
            if find == None:
                result.append(part)
            else:
                print("b")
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
                print(*line, sep="\t")
                self.printAPTAB(APTAB)
                for macroDefLine in self.macroDefTable[mdtp:]:
                    if macroDefLine == "MEND":
                        break
                    else:
                        self.output.append(self.tupleToPara(macroDefLine, APTAB))
                        print(*self.tupleToPara(macroDefLine, APTAB), sep="\t")
                print("\n")
        self.writeOutputFile()
        self.macroDefTableFile.close()
        self.macroNameTableFile.close()
        self.paraNameTableFile.close()
        self.keyParaNameDefTableFile.close()
    
    def writeOutputFile(self):
        for value in self.output:
            line = ""
            for i in range(len(value)):
                line += str(value[i]) + "\t"
            line += "\n"
            self.outputFile.write(line)
        self.outputFile.close()

obj = macroPass2()
obj.readMacroNameTable()
obj.readMacroDefTable()
obj.readKeyParaNameTable()
obj.readParaNameTable()
obj.parseFile()