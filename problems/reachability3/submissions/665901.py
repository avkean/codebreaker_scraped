'''
to the problemsetter of reachability3
PLEASE STOP SETTING JOKE PROBLEMS
PLEASE JUST STAY IN TYX'S STOMACH
'''
def solve():
        n = int(input())
        l = list(map(int,input().split()))
        linv = [[] for _ in range(n+1)]
        adj = [[] for _ in range(n)]
        possi = [[2] for _ in range(n)]
        edge = [[0] for _ in range(n)]
        vis = [0] * n
        par = [0] * n
        fin = [0] * (n - 1)
        tar = [0] * n
        for i, li in enumerate(l):
                linv[li].append(i)
        for i in range(n-1):
                u, v = map(int,input().split())
                u -= 1
                v -= 1
                adj[u].append([v, i])
                adj[v].append([u, ~i])
        for i in range(1,n+1):
                for j in linv[i]:
                        if(not vis[j]):
                                q = [j]
                                p = 0
                                vis[j] = 1
                                while(len(q) > p):
                                        x = q[p]
                                        p += 1
                                        for y, e in adj[x]:
                                                if(l[y] < l[x]):
                                                        possi[x].append(possi[x][-1] | (possi[x][-1] << l[y]))
                                                        edge[x].append([e, y])
                                                elif(l[y] == l[x] and not vis[y]):
                                                        q.append(y)
                                                        vis[y] = 1
                                                        par[y] = [x, e]
                                        possi[x][-1] &= ((2 << i) - 1)
                                for y in q[:0:-1]:
                                        x, e = par[y]
                                        if(possi[y][-1] & (1 << i)):
                                                possi[y][-1] |= 1
                                        def conv(a, b):
                                                if(bin(a).count('1') < bin(b).count('1')):
                                                        a, b = b, a
                                                ans = 0
                                                strB = bin(b)[:1:-1]
                                                for z, c in enumerate(strB):
                                                        if(c == '1'):
                                                                ans |= (a << z)
                                                return ans
                                        possi[x].append(conv(possi[x][-1],possi[y][-1]))
                                        edge[x].append([~e, y])
                                        possi[x][-1] &= ((2 << i) - 1)
                                if(possi[j][-1] & (1 << i)):
                                        tar[j] = i
                                        def st(e, v):
                                                if(e >= 0):
                                                        fin[e] = v
                                                else:
                                                        if(v == 3):
                                                                v = 2
                                                        elif(v == 2):
                                                                v = 3
                                                        fin[~e] = v 
                                        for k in q:
                                                for m in range(len(possi[k])-1,0,-1):
                                                        if(l[edge[k][m][1]] < l[k]):
                                                                if(possi[k][m-1] & (1 << tar[k])):
                                                                        st(edge[k][m][0], 4)
                                                                else:
                                                                        st(edge[k][m][0], 2)
                                                                        tar[k] -= l[edge[k][m][1]]
                                                        else:
                                                                b1 = bin(possi[k][m-1])[:1:-1]
                                                                b2 = bin(possi[edge[k][m][1]][-1])[:1:-1]
                                                                for o in range(tar[k] + 1):
                                                                        if(o < len(b1) and b1[o] == '1' and tar[k] - o < len(b2) and b2[tar[k] - o] == '1'):
                                                                                tar[edge[k][m][1]] = tar[k] - o
                                                                                tar[k] = o
                                                                                if(tar[edge[k][m][1]] == 0):
                                                                                        tar[edge[k][m][1]] = i
                                                                                        st(edge[k][m][0], 4)
                                                                                else:
                                                                                        st(edge[k][m][0], 1)
                                                                                break
                                                if(tar[k] != 1):
                                                        print(1//0)
                                else:
                                        print("NO")
                                        return
        print("YES")
        print("".join([str(i) for i in fin]))
solve()