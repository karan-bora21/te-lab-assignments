import re
default = re.compile(r'&(\w+)(=)?(\w+)?')
tab = "\t"
end = "\n"

class macroPass1:
    def __init__(self):
        self.macroNameTable = {}
        self.macroDefTable = []
        self.paraNameTable = {}
        self.keyParaNameTable = []
        self.kpdtp = 1
        self.mdtp = 1
        self.ICPointer = 0
        self.inputFile = open("input.txt", "r")
        self.macroNameTableFile = open("macroNameTable.txt", "w")
        self.macroDefTableFile = open("macroDefTable.txt", "w")
        self.paraNameTableFile = open("paraNameTable.txt", "w")
        self.keyParaNameTableFile = open("keyParaNameTable.txt", "w")
        self.ICFile = open("IC.txt", "w")

    def convertToTuple(self, param, curr_macro):
        array = self.paraNameTable[curr_macro] 
        idx = array.index(param) + 1
        return "(P," + str(idx) + ")"
    
    def parseFile(self):
        inMacroDef = False
        curr_macro = None
        lines = self.inputFile.readlines()
        print("1")
        for line in lines:
            line = line.strip("\n")
            line = line.split("\t")
            part_1 = line[0]
            part_2 = []
            if len(line) > 1:
                part_2 = line[1]
                part_2 = part_2.split(", ")
            if part_1 == "START":
                break
            self.ICPointer += 1
            
            if part_1 == "MACRO":
                inMacroDef = True
                continue
            
            elif inMacroDef == True:
                self.paraNameTable[part_1] = []
                curr_macro = part_1
                keyCount = 0
                ppCount = 0
                for para in part_2:
                    find = default.search(para)
                    self.paraNameTable[part_1].append(find.groups()[0])
                    if find.group(2) == None:
                        ppCount += 1
                    else:
                        keyCount += 1
                        if find.group(3) == None:
                            self.keyParaNameTable.append((find.group(1), '----'))
                        else:
                            self.keyParaNameTable.append((find.group(1), find.group(3)))
                inMacroDef = False
                if keyCount == 0:
                    self.macroNameTable[part_1] = [ppCount, keyCount, self.mdtp, 0]
                else:
                    self.macroNameTable[part_1] = [ppCount, keyCount, self.mdtp, self.kpdtp]
                self.kpdtp += keyCount
            
            elif part_1 == "MEND":
                self.macroDefTable.append([])
                self.macroDefTable[-1].append("MEND")
                self.mdtp += 1
                curr_macro = None
            
            else:
                self.macroDefTable.append([])
                self.macroDefTable[-1].append(part_1)
                for para in part_2:
                    find = default.search(para)
                    if find != None:
                        self.macroDefTable[-1].append(self.convertToTuple(find.group(1), curr_macro))
                    else:
                        self.macroDefTable[-1].append(para)
                self.mdtp += 1
        
        while self.ICPointer < len(lines):
            self.ICFile.write(lines[self.ICPointer])
            self.ICPointer += 1
        self.inputFile.close()
        self.ICFile.close()
    
    def writeMacroDefTable(self):
        for value in self.macroDefTable:
            line = ""
            for i in value:
                line += str(i) + tab
            line += end
            print(line)
            self.macroDefTableFile.write(line)
        self.macroDefTableFile.close()
    
    def writeMacroNameTable(self):
        for key, value in self.macroNameTable.items():
            line = ""
            line += str(key) + tab
            for i in value:
                line += str(i) + tab
            line += end
            print(line)
            self.macroNameTableFile.write(line)
        self.macroNameTableFile.close()

    def writeParaNameTable(self):
        for key, value in self.paraNameTable.items():
            line = ""
            line += str(key) + tab
            for i in value:
                line += str(i) + tab
            line += end
            print(line)
            self.paraNameTableFile.write(line)
        self.paraNameTableFile.close()
    
    def writeKeyParaNameTable(self):
        for value in self.keyParaNameTable:
            line = ""
            line += value[0] + tab + value[1] + end
            print(line)
            self.keyParaNameTableFile.write(line)
        self.keyParaNameTableFile.close()

                        

obj = macroPass1()
obj.parseFile()
obj.writeMacroDefTable()
obj.writeMacroNameTable()
obj.writeParaNameTable()
obj.writeKeyParaNameTable()
