def getPow2CompIndexes(n):
  #cut off the '0b', then reverse
  binStr=bin(n)[2:][::-1]
  compIndexes=[]
  for i,char in enumerate(binStr):
    if char=='1':
      compIndexes.append(i)
  return compIndexes

t=int(input())
for _ in range(t):
  a,b,m=[int(e) for e in input().split()]
  compIndexes=getPow2CompIndexes(b)
  currVal=a
  allVals=[currVal]
  for i in range(max(compIndexes)):
    currVal=(currVal**2)%m
    allVals.append(currVal)

  result=1
  for i in compIndexes:
    result=(result*allVals[i])%m
  
  print(result)