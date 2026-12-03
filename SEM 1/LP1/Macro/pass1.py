import re
default = re.compile(r'&(\w+)(=)?(\w+)?')
endline = "\n"
tab = "\t"

class macroPass1:
    def __init__(self):
        #Hash Map -> key is name of macro, value is array containing pp, kp, mdtp, kpdtp
        self.macroNameTable = {}
        #Simple Array
        self.macroDefTable = []
        self.macroDefTablePointer = 1
        #Simple array containing the keyword parameters and their value assigned
        self.keywordParamDefTable = []
        self.keywordParamDefTablePointer = 1
        #Hash Map -> key is name of macro, value is array containing parameter name
        self.paraNameTable = {}
        self.inputFile = open('input.txt', mode="r")
        self.ICPointer = 0
        self.ICFile = open("IntermediateCode.txt", mode="w")
        self.macroNameTableFile = open("macroNameTable.txt", mode="w")
        self.macroDefTableFile = open("macroDefTable.txt", mode="w")
        self.keywordParamDefTableFile = open("keywordParamDefTable.txt", mode="w")
        self.paraNameTableFile = open("paraNameTable.txt", mode="w")

    def convertToTuple(self, param, currentMacro):
        id = self.paraNameTable[currentMacro].index(param) + 1
        return "(P," + str(id) + ")"
        
    def parseFile(self):
        lines = self.inputFile.readlines()
        inMacroDef = False
        currMacroName = None
        for line in lines:
            line = line.strip("\n")
            line = line.split("\t")
            part1 = line[0]
            if part1 == "START":
                break
            self.ICPointer += 1
            part2 = []
            if(len(line) > 1):
                part2 = line[1].split(", ")

            if part1 == "MACRO":
                inMacroDef = True
                continue
            elif inMacroDef == True:
                self.paraNameTable[part1] = []
                currMacroName = part1
                positionalParaCount = 0
                keywordParaCount = 0
                for para in part2:
                    find = default.search(para)
                    self.paraNameTable[part1].append(find.groups()[0])
                    if find.group(2) == None:
                        positionalParaCount += 1
                    else:
                        keywordParaCount += 1
                        if find.group(3) == None:
                            self.keywordParamDefTable.append((find.group(1), "----"))
                        else:
                            self.keywordParamDefTable.append((find.group(1), find.group(3)))
                inMacroDef = False
                if keywordParaCount == 0:
                    self.macroNameTable[part1] = [positionalParaCount, keywordParaCount, self.macroDefTablePointer, 0]
                else:
                    self.macroNameTable[part1] = [positionalParaCount, keywordParaCount, self.macroDefTablePointer, self.keywordParamDefTablePointer]
                self.keywordParamDefTablePointer += keywordParaCount
            elif part1 == "MEND":
                self.macroDefTable.append([])
                self.macroDefTable[-1].append("MEND")
                self.macroDefTablePointer += 1
                currMacroName = None
            else:
                self.macroDefTable.append([])
                self.macroDefTable[-1].append(part1)
                for para in part2:
                    find = default.search(para)
                    if find != None:
                        self.macroDefTable[-1].append(self.convertToTuple(find.group(1), currMacroName))
                    else:
                        self.macroDefTable[-1].appned(para)
                self.macroDefTablePointer += 1
        
        while self.ICPointer < len(lines):
            line = lines[self.ICPointer]
            self.ICFile.write(line)
            self.ICPointer += 1
        self.ICFile.close()
        self.inputFile.close()
        

    def writeKeywordParamDefTable(self):
        print("\nKeyword Parameter Default Table:")
        counter = 1
        for value in self.keywordParamDefTable:
            line = value[0] + tab + value[1] + endline
            self.keywordParamDefTableFile.write(line)
            print(counter,line,end="",sep="\t")
            counter += 1
        self.keywordParamDefTableFile.close()

    def writeMacroNameTable(self):
        line = "Name" + tab + "PP" + tab + "KP" + tab + "MDTP" + tab + "KPDTP" + endline
        print("\nMacro Name Table:")
        print(line,end="")
        self.macroNameTableFile.write(line)
        for key,value in self.macroNameTable.items():
            line = key
            for ele in value:
                line += tab + str(ele)
            line += endline
            print(line,end="")
            self.macroNameTableFile.write(line)
        self.macroNameTableFile.close()
    
    def writeParamNameTable(self):
        print("\nParameter Name Table:")
        for key,value in self.paraNameTable.items():
            line = key
            for param in value:
                line += tab + param
            line += endline
            print(line,end="")
            self.paraNameTableFile.write(line)
        self.paraNameTableFile.close()
    
    def writeMacroDefTable(self):
        print("\nMacro Definition Table:")
        counter = 1
        for value in self.macroDefTable:
            line = ""
            for item in value:
                line += item + tab
            line += endline
            print(counter,line,end="",sep="\t")
            self.macroDefTableFile.write(line)
            counter += 1
        self.macroDefTableFile.close()

obj = macroPass1()
obj.parseFile()
obj.writeKeywordParamDefTable()
obj.writeMacroNameTable()
obj.writeParamNameTable()
obj.writeMacroDefTable()


