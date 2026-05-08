#include <bits/stdc++.h>
using namespace std;
const int M = 5e5, N = 1e5 + 10, inf = 1e9;
int nxt[M], to[M], len[M], fir[N], cnt = 1, S, T, m, c, n1, n2, vis[N], cur[N], dis[N];
void add(int u, int v, int w) {
    nxt[++cnt] = fir[u];
    to[cnt] = v;
    len[cnt] = w;
    fir[u] = cnt;
}
void adde(int u, int v, int w = 1) {
    add(u, v, w);
    add(v, u, 0);
}
int DFS(int u, int res) {
    if (u == T)
        return res;

    int reg = res;

    for (int i = cur[u]; i; i = nxt[i])
        if (dis[to[i]] == dis[u] + 1 && len[i]) {
            cur[u] = i;
            int v = to[i];
            int q = DFS(v, min(res, len[i]));

            if (!q)
                dis[v] = inf;

            res -= q;
            len[i] -= q;
            len[i ^ 1] += q;

            if (!res)
                break;
        }

    return reg - res;
}
int q[N];
bool BFS() {
    memset(dis, -1, sizeof(dis));
    int head = 0, tail = 1;
    q[tail] = S;
    dis[S] = 0;

    while (head < tail) {
        int u = q[++head];

        for (int i = fir[u]; i; i = nxt[i])
            if (!~dis[to[i]] && len[i])
                dis[to[i]] = dis[u] + 1, q[++tail] = to[i];
    }

    return dis[T] != -1;
}
void dinic(int maxn) {
    while (BFS()) {
        for (int i = 1; i <= maxn; i++)
            cur[i] = fir[i];

        DFS(S, inf);
    }
}
void Dfs(int u) {
    if (vis[u])
        return ;

    vis[u] = 1;

    for (int i = fir[u]; i; i = nxt[i])
        if (len[i] != 0)
            Dfs(to[i]);
}
int main() {
    S = 1, T = 2;
    scanf("%d%d", &m, &c);
    scanf("%d", &n1);

    for (int i = 1, x, y; i <= n1; i++)
        scanf("%d%d", &x, &y), adde(S, 2 + m + c + i), adde(2 + m + c + i, 2 + x), adde(2 + m + c + i, 2 + m + y);

    scanf("%d", &n2);

    for (int i = 1, x, y; i <= n2; i++)
        scanf("%d%d", &x, &y), adde(2 + x, 2 + m + c + n1 + i), adde(2 + m + y, 2 + m + c + n1 + i),
              adde(2 + m + c + n1 + i, T);

    dinic(2 + m + c + n1 + n2);
    Dfs(S);

    for (int i = 1; i <= n1; i++) {
        if (vis[i + 2 + m + c] || len[6 * i - 4])
            puts("0");
        else
            puts("1");
    }
}