import sympy as sp

locations = set()
equationCount=0
with open("input", "r") as file:
    lines = [line.split() for line in file]
    for line in lines:
        equationCount+=1
        for word in line:
            if word.isupper():
                locations.add(word)


keyToId={}
keysString=""

for i,key in enumerate(locations):
    keyToId[key]=i
    keysString+=key
    keysString+=" "

keysString = keysString[:-1]

rows=equationCount
cols=len(keyToId)

matrix = [[0 for _ in range(cols)] for _ in range(rows)]

solutionsA=[]
solutionsB=[]

with open("input", "r") as file:
    lines = [line.split() for line in file]
    for i, line in enumerate(lines):
        if line[2]=="at":
            a,b=map(int,line[3].split(","))
            matrix[i][keyToId[line[0]]]=1
            solutionsA.append(a)
            solutionsB.append(b)
        if line[3]=="from":
            a,b=map(int,line[2].split(","))
            matrix[i][keyToId[line[0]]]=1
            matrix[i][keyToId[line[4]]]=-1
            solutionsA.append(a)
            solutionsB.append(b)
        if line[2]=="between":
            solutionsA.append(0)
            solutionsB.append(0)
            a = keyToId[line[0]]
            b = keyToId[line[3]]
            c = keyToId[line[5]]
            matrix[i][a]=2
            matrix[i][b]=-1
            matrix[i][c]=-1
            

A=sp.Matrix(matrix)
b1=sp.Matrix(solutionsA)
b2=sp.Matrix(solutionsB)

variables = sp.symbols(keysString)
solutionA = sp.linsolve((A, b1), variables)
solutionB = sp.linsolve((A, b2), variables)


resultA = next(iter(solutionA))
resultB = next(iter(solutionB))
solution_dictA = dict(zip(variables, resultA))
solution_dictB = dict(zip(variables, resultB))
print(solution_dictA[sp.Symbol("X")],",",solution_dictB[sp.Symbol("X")],sep="")