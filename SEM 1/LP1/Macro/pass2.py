import re
default = re.compile(r'&?(\w+)(=)?(\w+)?')
parameter = re.compile(r'\(P,(\d+)\)')

class macroPass2:
    def __init__(self):
        #Hash map -> Key is Macro Name and Value is pp, kp, mdtp, kpdtp
        self.macroNameTable = {}
        #Simple Array
        self.macroDefTable = []
        #Hash map -> Key is Macro Name and Value is array containing tuples(name, value) 
        self.keywordParaDefTable = {}
        #Hash map -> Key is Macro Name and Value is array containing name of parameters
        self.paraNameTable = {}
        self.ICFile = open("IntermediateCode.txt", mode="r")
        self.keywordParamDefTableFile = open("keywordParamDefTable.txt", mode="r")
        self.macroDefTableFile = open("macroDefTable.txt", mode="r")
        self.macroNameTableFile = open("macroNameTable.txt", mode="r")
        self.paraNameTableFile = open("paraNameTable.txt", mode="r")
        self.output = []
        self.outputFile = open("output.txt", mode="w")

    def readMacroDefTable(self):
        self.macroDefTable.append([])
        for line in self.macroDefTableFile.readlines():
            line = line.strip("\n")
            line = line.split("\t")
            self.macroDefTable.append(line[:-1])
    
    def readMacroNameTable(self):
        skipLine = False
        for line in self.macroNameTableFile.readlines():
            line = line.strip("\n")
            line = line.split("\t")
            if(skipLine == False):
                skipLine = True
                continue
            else:
                self.macroNameTable[line[0]] = line[1:]
    
    def readKeywordParaDefTable(self):
        lines = self.keywordParamDefTableFile.readlines()
        for macroname, value in self.macroNameTable.items():
            numOfKeywordParam = int(value[1])
            kpdtp = int(value[3])
            self.keywordParaDefTable[macroname] = {}
            for i in range(kpdtp, numOfKeywordParam+kpdtp):
                line = lines[i-1].strip("\n").split("\t")
                self.keywordParaDefTable[macroname][line[0]] = line[1]
    
    def readParaNameTable(self):
        for line in self.paraNameTableFile.readlines():
            line = line.strip("\n")
            line = line.split("\t")
            self.paraNameTable[line[0]] = line[1:]
    
    def createAPTAB(self, macroName):
        APTAB = []
        APTAB.append(self.paraNameTable[macroName])
        APTAB.append([])
        APTAB.append([])
        keywordParaDict = self.keywordParaDefTable[macroName]
        for i in APTAB[0]:
            if i in keywordParaDict:
                APTAB[1].append(keywordParaDict[i])
                if keywordParaDict[i] == "----":
                    APTAB[2].append(None)
                else:
                    APTAB[2].append(keywordParaDict[i])
            else:
                APTAB[1].append(None)
                APTAB[2].append(None)
        return APTAB
    
    def printAPTAB(self, APTAB):
        print("APTAB:")
        for i in range(len(APTAB[2])):
            print(i+1,APTAB[2][i],sep="\t")
        print()

    def tupleToParam(self, line:list, APTAB:list) -> list:
        result = []
        for part in line:
            find = parameter.search(part)
            if find == None:
                result.append(part)
            else:
                idx = int(find.group(1)) - 1
                result.append(APTAB[2][idx])
        return result

    def parseFile(self):
        for line in self.ICFile.readlines():
            line = line.strip("\n")
            line = line.split("\t")
            part1 = line[0]

            if part1 not in self.macroNameTable:
                self.output.append(line)
            else:
                part2 = line[1].split(", ")
                APTAB = self.createAPTAB(part1)
                for param in range(len(part2)):
                    find = default.search(part2[param])

                    if find.group(2) == None:
                        APTAB[2][param] = find.group(1)
                    else:
                        idx = APTAB[0].index(find.group(1))
                        APTAB[2][idx] = find.group(3)
                mdtp = int(self.macroNameTable[part1][2])
                print(*line, sep="\t")
                self.printAPTAB(APTAB)
                for macroDefLine in self.macroDefTable[mdtp:]:
                    print(macroDefLine)
                    if macroDefLine[0] == "MEND":
                        break
                    else:
                        self.output.append(self.tupleToParam(macroDefLine, APTAB))
                        print(*self.tupleToParam(macroDefLine, APTAB), sep="\t")
                print("\n")
        self.writeOutputFile()
        self.keywordParamDefTableFile.close()
        self.macroDefTableFile.close()
        self.macroNameTableFile.close()
        self.paraNameTableFile.close()

    def writeOutputFile(self):
        for value in self.output:
            line = "\t".join(value)
            line += "\n"
            self.outputFile.write(line)
        self.outputFile.close


pass2 = macroPass2()
pass2.readMacroDefTable()
pass2.readMacroNameTable()
pass2.readKeywordParaDefTable()
pass2.readParaNameTable()
pass2.parseFile()





