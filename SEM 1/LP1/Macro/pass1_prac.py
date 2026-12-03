import re
default = re.compile(r'&(\w+)(=)?(\w+)?')
endline = "\n"
tab = "\t"

class macroPass1:
    def __init__(self):
        self.macroNameTable = {}
        self.macroDefTable = []
        self.mdtp = 1
        self.paraNameTable = {}
        self.keywordParaDefTable = []
        self.kpdtp = 1
        self.ICPointer = 0
        self.inputFile = open("input.txt", "r")
        self.macroNameTableFile = open("macroNameTable.txt", "w")
        self.macroDefTableFile = open("macroDefTable.txt", "w")
        self.paraNameTableFile = open("paraNameTable.txt", "w")
        self.keywordParaDefTableFile = open("keywordParaDefTable.txt", "w")
        self.ICFile = open("ICFile.txt", "w")

    def convertToTuple(self, string, curr_macro):
        id = self.paraNameTable[curr_macro].index(string) + 1
        return "(P, " + str(id) +")"
    
    def parseFile(self):
        inMacroDef = False
        currMacroName = None
        lines = self.inputFile.readlines()

        for line in lines:
            line = line.strip("\n")
            line = line.split("\t")
            part_1 = line[0]
            if part_1 == "START":
                break
            part_2 = []
            self.ICPointer += 1
            if len(line) > 1:
                part_2 = line[1].split(", ")
            
            
            if part_1 == "MACRO":
                inMacroDef = True
                continue
            
            elif inMacroDef == True:
                self.paraNameTable[part_1] = []
                currMacroName = part_1
                posiCount = 0
                keyCount = 0
                for param in part_2:
                    find = default.search(param)
                    self.paraNameTable[part_1].append(find.groups()[0])
                    if find.group(2) == None:
                        posiCount += 1
                    else:
                        keyCount += 1
                        if find.group(3) == None:
                            self.keywordParaDefTable.append((find.group(1), '----'))
                        else:
                            self.keywordParaDefTable.append((find.group(1), find.group(3)))
                if keyCount == 0:
                    self.macroNameTable[part_1] = [posiCount, keyCount, self.mdtp, 0]
                else:
                    self.macroNameTable[part_1] = [posiCount, keyCount, self.mdtp, self.kpdtp]
                self.kpdtp += keyCount
                inMacroDef = False
            
            elif part_1 == "MEND":
                self.macroDefTable.append([])
                self.macroDefTable[-1].append("MEND")
                self.mdtp += 1
                currMacroName = None
            
            else:
                self.macroDefTable.append([])
                self.macroDefTable[-1].append(part_1)
                for para in part_2:
                    find = default.search(para)
                    if find != None:
                        self.macroDefTable[-1].append(self.convertToTuple(find.group(1), currMacroName))
                    else:
                        self.macroDefTable[-1].append(para)
                self.mdtp += 1
        while self.ICPointer < len(lines):
            line = lines[self.ICPointer]
            self.ICFile.write(line)
            self.ICPointer += 1
        self.ICFile.close()
        self.inputFile.close()

    def writeKeywordParamDefTable(self):
        print("\nKeyword Parameter Default Table:")
        counter = 1
        for value in self.keywordParaDefTable:
            line = value[0] + tab + value[1] + endline
            self.keywordParaDefTableFile.write(line)
            print(counter,line,end="",sep="\t")
            counter += 1
        self.keywordParaDefTableFile.close()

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
obj.writeMacroDefTable()
obj.writeMacroNameTable()
obj.writeParamNameTable()
