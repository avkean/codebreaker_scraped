N = int(input()) 
myList = list(input().split()) 
target = "8" 
mynewlist = [] 
for e in myList:
    if e == target:
        mynewlist.append(e)
print(len(mynewlist))