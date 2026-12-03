class Mnemonics:
    def __init__(self):
        self.AD = {
            "START" : 1,
            "END" : 2,
            "ORIGIN" : 3,
            "EQU" : 4,
            "LTORG" : 5
        }
        self.DL = {
            "DC" : 1,
            "DS" : 2,
        }
        self.IS = {
            "STOP" : 0,
            "ADD" : 1,
            "SUB" : 2,
            "MULT" : 3,
            "MOVER" : 4,
            "MOVEM" : 5,
            "COMP" : 6,
            "BC" : 7,
            "DIV" : 8,
            "READ" : 9,
            "PRINT" : 10
        }
        self.RG = {
            "AREG" : 1,
            "BREG" : 2,
            "CREG" : 3,
            "DREG" : 4
        }
        self.CC = {
            "LT" : 1,
            "LE" : 2,
            "EQ" : 3,
            "GT" : 4,
            "GE" : 5,
            "ANY" : 6
        }
    
    def getClassType(self, string):
        if string in self.AD:
            return "AD"
        elif string in self.RG:
            return "RG"
        elif string in self.DL:
            return "DL"
        elif string in self.CC:
            return "CC"
        elif string in self.IS:
            return "IS"
        else:
            return ""
        
    def getMachineCode(self, string):
        if string in self.AD:
            return self.AD[string]
        elif string in self.RG:
            return self.RG[string]
        elif string in self.DL:
            return self.DL[string]
        elif string in self.CC:
            return self.CC[string]
        elif string in self.IS:
            return self.IS[string]
        else:
            return -1

class pass1:
    def __init__(self):
        self.lookup = Mnemonics()
        self.IC = []
        self.poolTab = [0]
        self.litTab = {}
        self.litTabPtr = 0
        self.litTabIdx = 0
        self.symTab = {}
        self.location = 0
        self.inputFile = open("input.txt", "r")
        self.ICFile = open("IC.txt", "w")
        self.symTabFile = open("SymTab.txt", "w")
        self.litTabFile = open("LitTab.txt", "w")
        self.poolTabFile = open("PoolTab.txt", "w")

    def calLocation(self, string):
        if "+" in string:
            string = string.split("+")
            return self.symTab[string[0]]+int(string[1])
        elif "-" in string:
            string = string.split("-")
            return self.symTab[string[0]]-int(string[1])
        else:
            return self.symTab[string]
    
    def parseFile(self):
        for line in self.inputFile.readlines():
            line = line.strip("\n")
            line = line.split("\t")
            self.IC.append([])
            #For Label
            if line [0] != "":
                if line[0] in self.symTab:
                    self.symTab[line[0]] = self.location
                else:
                    self.symTab[line[0]] = self.location
            
            #For AD
            if line[1] == "START":
                self.IC[-1].append(('AD',1))
                self.location = int(line[2])
                self.IC[-1].append(('C',self.location))
            
            elif line[1] == "LTORG":
                for i in range(self.poolTab[-1], len(self.litTab)):
                    self.litTab[i][1] = self.location
                    self.IC[-1].append(('DL',1))
                    self.IC[-1].append(('L', self.litTab[i][0]))
                    self.IC[-1].append(self.location)
                    self.location += 1
                    self.litTabPtr += 1
                    if i < len(self.litTab) - 1:
                        self.IC.append([])
                self.poolTab.append(self.litTabPtr)
            
            elif line[1] == "END":
                self.IC[-1].append(('AD',2))
                if self.litTabPtr != len(self.litTab):
                    for i in range(self.poolTab[-1], len(self.litTab)):
                        self.litTab[i][1] = self.location
                        self.IC[-1].append(('DL',1))
                        self.IC[-1].append(('L', self.litTab[i][0]))
                        self.IC[-1].append(self.location)
                        self.location += 1
                        self.litTabPtr += 1
                        if i < len(self.litTab) - 1:
                            self.IC.append([])
                    self.poolTab.append(self.litTabPtr)
            
            elif line[1] == "ORIGIN":
                self.IC[-1].append(('AD,3'))
                self.location = self.calLocation(line[2])
                self.IC[-1].append(('C',self.location))
            
            elif line == "EQU":
                newLoc = self.calLocation(line[2])
                self.symTab[line[0]] = newLoc
                self.IC[-1].append(('AD',4))
                self.IC[-1].append(('C',newLoc))

            elif line[1] == "DC":
                self.IC[-1].append(('DL',1))
                self.IC[-1].append(('C',int(line[2])))
                self.IC[-1].append(self.location)
                self.location += 1
            
            elif line[1] == "DS":
                self.IC[-1].append(('DL',2))
                self.IC[-1].append(('C',int(line[2])))
                self.IC[-1].append(self.location)
                self.location += int(line[2])

            #For opcode
            elif line[1] == "STOP":
                self.IC[-1].append(('IS',0))
                self.IC[-1].append(self.location)
                self.location += 1
            
            elif line[1] == "BC":
                self.IC[-1].append(('IS',7))
                classType = self.lookup.getClassType(line[2])
                machineCode = self.lookup.getMachineCode(line[2])
                self.IC[-1].append((classType,machineCode))
                if line[3] not in self.symTab:
                    self.symTab[line[3]] = None
                symTabKeys = list(self.symTab.keys())
                idx = symTabKeys.index(line[3])
                self.IC[-1].append(('S',idx))
                self.IC[-1].append(self.location)
                self.location += 1
            
            else:
                #For opcode
                classType = self.lookup.getClassType(line[1])
                machineCode = self.lookup.getMachineCode(line[1])
                self.IC[-1].append((classType,machineCode))

                #For operand1
                classType = self.lookup.getClassType(line[2])
                machineCode = self.lookup.getMachineCode(line[2])
                self.IC[-1].append((classType,machineCode))

                #For operand2
                if "=" in line[3]:
                    constant = line[3].strip("=")
                    constant = int(constant.strip("'"))
                    self.litTab[self.litTabIdx] = [constant,None]
                    self.IC[-1].append(('L',self.litTabIdx))
                    self.IC[-1].append(self.location)
                    self.litTabIdx += 1

                else:
                    if line[3] in self.symTab:
                        symTabKeys = list(self.symTab.keys())
                        idx = symTabKeys.index(line[3])
                        self.IC[-1].append(('S',idx))
                        self.IC[-1].append(self.location)
                    
                    else:
                        self.symTab[line[3]] = None
                        symTabKeys = list(self.symTab.keys())
                        idx = symTabKeys.index(line[3])
                        self.IC[-1].append(('S',idx))
                        self.IC[-1].append(self.location)
                self.location += 1
        self.writeICFile()
        self.writeSymTab()
        self.writeLitTab()
        self.writePoolTab()
    
    def writeICFile(self):
        for value in self.IC:
            line = ""
            for i in value:
                line += str(i) + "\t"
            line += "\n"
            print(line)
            self.ICFile.write(line)
        self.ICFile.close()
    
    def writeSymTab(self):
        for key, value in self.symTab.items():
            line = ""
            line += str(key) + "\t" + str(value) + "\n"
            print(line)
            self.symTabFile.write(line)
        self.symTabFile.close()
    
    def writeLitTab(self):
        for key, value in self.litTab.items():
            line = ""
            line += str(key) + "\t"
            for i in value:
                line += str(i) + "\t"
            line += "\n"
            print(line)
            self.litTabFile.write(line)
        self.litTabFile.close()

    def writePoolTab(self):
        for i in self.poolTab:
            line = str(i) + "\n"
            print(line)
            self.poolTabFile.write(line)
        self.poolTabFile.close()


obj = pass1()
obj.parseFile()
                    
            
            

