import sys
sys.setrecursionlimit(1000000)
def toints(l):
 if l==[]:
  return []
 return [int(l[0])]+toints(l[1:])
def jn(s,t):
 if s==[]:
  return t
 if t==[]:
  return s
 if s[0]<t[0]:
  return [s[0]]+jn(s[1:],t)
 return [t[0]]+jn(t[1:],s)
def srt(l):
 if len(l)<2:
  return l
 p=len(l)//2
 return jn(srt(l[:p]),srt(l[p:]))
n=int(input())
l=toints(input().split())
print(*srt(l))