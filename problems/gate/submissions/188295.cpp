#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
#include <stack>
#define mp(x,y) make_pair(x,y)
using namespace std;
const int N = 1e5 + 10;
struct node {
    int to, next;
} a[N << 1];
int n, m, tot, op[N * 5], rx[N * 5], ry[N * 5];
int cnt, pos[N], ls[N], fa[N], down[N], low[N];
int siz[N], dep[N], son[N], top[N], rfn[N], ed[N];
stack<int> stk;
vector<int> G[N];
void addl(int x, int y) {
    a[++tot].to = y;
    a[tot].next = ls[x];
    ls[x] = tot;
    return;
}
void dfs1(int x) {
    while (!stk.empty() && pos[stk.top()] > pos[x])
        down[stk.top()] = x, stk.pop();

    //考虑若y>x那么只有往y那部分跑的pos会小于pos[y]
    stk.push(x);
    siz[x] = 1;

    for (int i = 0; i < G[x].size(); i++) {
        int y = G[x][i];
        fa[y] = x;
        dep[y] = dep[x] + 1;
        dfs1(y);
        siz[x] += siz[y];

        if (siz[y] > siz[son[x]])
            son[x] = y;
    }

    return;
}
void dfs2(int x) {
    rfn[x] = ++cnt;

    if (son[x]) {
        top[son[x]] = top[x];
        dfs2(son[x]);
    }

    for (int i = 0; i < G[x].size(); i++) {
        int y = G[x][i];

        if (y == son[x])
            continue;

        top[y] = y;
        dfs2(y);
    }

    ed[x] = cnt;
    return;
}
int LCA(int x, int y) {
    while (top[x] != top[y]) {
        if (dep[top[x]] < dep[top[y]])
            swap(x, y);

        x = fa[top[x]];
    }

    return (dep[x] < dep[y]) ? x : y;
}
int gtop(int x, int y) {
    while (top[x] != top[y]) {
        if (fa[top[x]] == y)
            return top[x];

        x = fa[top[x]];
    }

    return son[y];
}
bool gfir(int x, int y) {
    int z = gtop(x, y);
    return (rfn[x] <= rfn[low[z]] && rfn[low[z]] <= ed[x]);
}
struct LCT {
    int t[N][2], fa[N], cfa[N], w[N], c[N], son[N];
    bool Nroot(int x) {
        return fa[x] && (t[fa[x]][0] == x || t[fa[x]][1] == x);
    }
    bool Direct(int x) {
        return t[fa[x]][1] == x;
    }
    void PushUp(int x) {
        w[x] = w[t[x][0]] + w[t[x][1]] + c[x];
        return;
    }
    void Rotate(int x) {
        int y = fa[x], z = fa[y];
        int xs = Direct(x), ys = Direct(y);
        int w = t[x][xs ^ 1];

        if (Nroot(y))
            t[z][ys] = x;

        t[y][xs] = w;
        t[x][xs ^ 1] = y;

        if (w)
            fa[w] = y;

        fa[y] = x;
        fa[x] = z;
        PushUp(y);
        PushUp(x);
        return;
    }
    void Splay(int x) {
        while (Nroot(x)) {
            int y = fa[x];

            if (!Nroot(y))
                Rotate(x);
            else if (Direct(x) == Direct(y))
                Rotate(y), Rotate(x);
            else
                Rotate(x), Rotate(x);
        }

        return;
    }
    void Access(int x) {
        for (int y = 0; x; y = x, x = fa[x])
            Splay(x), t[x][1] = y, PushUp(x);

        return;
    }
    int MakeTop(int x) {
        Splay(x);

        if (!t[x][0])
            return fa[x];

        x = t[x][0];

        while (t[x][1])
            x = t[x][1];

        Splay(x);
        t[x][1] = 0;
        PushUp(x);
        return x;
    }
    void Mdf(int x, int w) {
        Splay(x);
        c[x] = w;
        PushUp(x);
        return;
    }
    int GetTop(int x) {
        Splay(x);

        while (t[x][0])
            x = t[x][0];

        return x;
    }
    int GetBot(int x) {
        Splay(x);

        while (t[x][1])
            x = t[x][1];

        return x;
    }
    void Ins(int x, int y) {
        if (x > y) {
            fa[y] = cfa[y] = x;
            c[y] = w[y] = 1;
            return;
        }

        int u, v;
        u = MakeTop(v = down[y]);
        Mdf(y, c[v]);
        Mdf(v, !u);
        fa[y] = u;
        fa[v] = y;

        if (son[u] == v)
            son[u] = y;

        if (u)
            son[y] = v;

        int z = 0, now = 0, low = x;

        while (x) {
            Splay(x);
            t[x][1] = z;
            PushUp(x);

            if (w[x]) {
                while (x) {
                    if (w[t[x][1]])
                        x = t[x][1];
                    else if (c[x])
                        break;
                    else
                        x = t[x][0];
                }

                if (x > y)
                    break;

                u = MakeTop(x);

                if (u > y)
                    break;

                Splay(low);
                t[low][1] = 0;

                if (son[low]) {
                    Splay(son[low]);
                    fa[son[low]] = u;
                    Mdf(son[low], 1);
                    son[low] = 0;
                }

                int pre = cfa[x];
                Mdf(x, 0);
                x = GetBot(x);
                Splay(x);

                if (now)
                    fa[now] = x, son[x] = t[x][1] = GetTop(now);

                now = x;
                z = 0;
                low = x = pre;
            } else
                z = x, x = fa[x];
        }

        cfa[y] = cfa[down[y]];
        cfa[down[y]] = y;

        if (now)
            now = GetTop(now), Mdf(now, 1), fa[now] = y;

        return;
    }
    pair<int, int> Ask(int x, int y) {
        if (x == y)
            return mp(0, 0);

        Access(x);
        Splay(x);
        int dis = 0, top = 0, pre = x;

        while (x)
            if (x < y)
                top = x, x = t[x][0];
            else
                x = t[x][1];

        Splay(top);
        x = t[top][1];

        if (!w[x])
            return mp(0, pre);

        dis = w[x];

        while (x) {
            if (w[t[x][0]])
                x = t[x][0];
            else if (c[x]) {
                if (t[x][0]) {
                    x = t[x][0];

                    while (t[x][1])
                        x = t[x][1];

                    return mp(dis, x);
                }

                return mp(dis, top);
            } else
                top = x, x = t[x][1];
        }

        return mp(dis, top);
    }
    int Query(int x, int y) {
        if (x == y)
            return 0;

        if (x > y)
            swap(x, y);

        int lca = LCA(x, y);

        if (lca == y) {
            pair<int, int> A = Ask(x, y);
            int ans = A.first + 2;

            if (gfir(A.second, y))
                ans--;

            return ans;
        }

        pair<int, int> A = Ask(x, lca);
        pair<int, int> B = Ask(y, lca);
        int ans = A.first + B.first + 3;

        if (gfir(A.second, lca) && gfir(B.second, lca))
            ans--;

        return ans;
    }
} T;
int find(int x) {
    return (fa[x] == x) ? (x) : (fa[x] = find(fa[x]));
}
int main() {
    scanf("%d%d", &n, &m);
    n = 1;

    for (int i = 1; i <= m; i++) {
        scanf("%d%d%d", &op[i], &rx[i], &ry[i]);
        n = max(n, ry[i]);

        if (op[i] == 1)
            addl(rx[i], ry[i]), addl(ry[i], rx[i]), pos[ry[i]] = i;
    }

    for (int i = 1; i <= n; i++)
        fa[i] = i;

    for (int x = 1; x <= n; x++)
        for (int i = ls[x]; i; i = a[i].next) {
            int y = a[i].to;

            if (find(y) < x)
                G[x].push_back(find(y)), fa[find(y)] = x;
        }

    fa[n] = 0;
    dep[n] = 1;
    dfs1(n);
    top[n] = n;
    dfs2(n);

    for (int x = 1; x <= n; x++)
        for (int i = ls[x]; i; i = a[i].next) {
            int y = a[i].to;

            if (x > y)
                low[gtop(y, x)] = y;
        }

    for (int i = 1; i <= m; i++) {
        if (op[i] == 1)
            T.Ins(rx[i], ry[i]);
        else
            printf("%d\n", T.Query(rx[i], ry[i]));
    }

    return 0;
}