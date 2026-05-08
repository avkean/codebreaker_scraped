#include <iostream>
#include <cstring>
#include <vector>
#define file(s) freopen(s".in","r",stdin),freopen(s".out","w",stdout)
#define inf 0x3f3f3f3f3f3f3f3f
#define mod 1000000007
#define ll long long
#define N 5005
using namespace std;
template<class T>void read(T &x) {
    T f = 1;
    x = 0;
    char c = getchar();

    while (c < '0' || c > '9') {
        if (c == '-')
            f = -1;

        c = getchar();
    }

    while ('0' <= c && c <= '9') {
        x = x * 10 + c - '0';
        c = getchar();
    }

    x *= f;
}
template<class T>void write(T x) {
    if (x < 0)
        putchar('-'), x = -x;

    int s[20], top = 0;

    while (s[++top] = x % 10, x /= 10);

    while (top)
        putchar(s[top--] + '0');

    putchar(' ');
}
template<class T, class...Ts>void write(T arg, Ts...args) {
    write(arg);
    write(args...);
}
template<class...Ts>void print(Ts...args) {
    write(args...);
    putchar('\n');
}
void cer() {
    cerr << '\n';
}
template<class T, class...Ts>void cer(T arg, Ts...args) {
    cerr << arg << ' ';
    cer(args...);
}
char _st;
int n, fa[N], c[N][2], vst[N], dep[N];
struct node {
    int x, y;
};
vector<node>vec[N];
vector<int>des[N];
void dfs(int x, int S, vector<node> &v) {
    if (vst[x] == S)
        return;

    vst[x] = S;
    v.push_back({S, x});
    dfs(c[x][0], S, v);
    dfs(c[x][1], S, v);
}
ll d[N], f[N][N], mnx[N], mny[N], mnw[N];
void dfs(int z) {
    dep[z] = dep[fa[z]] + 1;

    if (!c[z][0])
        f[z][z] = d[z];
    else if (!c[z][1]) {
        dfs(c[z][0]);

        for (auto [w, v] : vec[c[z][0]])
            f[z][v] = min(f[z][v], f[w][v] + d[z]);

        for (auto [w, u] : vec[c[z][0]])
            f[u][z] = min(f[u][z], f[u][w] + d[u] + d[z] * (dep[w] - dep[z]));
    } else {
        dfs(c[z][0]);
        dfs(c[z][1]);

        for (int _ = 0; _ <= 1; ++_) {
            int L =  c[z][_], R = c[z][_ ^ 1];

            for  ( int y : des [ L ] ) 
                mnx [ y ]  = inf ;

            for  ( auto  [ x , y ]  : vec [ L ] ) 
                mnx [ y ]  =  min ( mnx [ y ] , f [ x ] [ y ] ) ;

            for (int w : des[R])
                mny[w] = inf;

            for (int w : des[R])
                for (int y : des[L])
                    mny[w] = min(mny[w], (dep[y] - dep[z]) * d[w] + mnx[y]);

            for (auto [w, v] : vec[R])
                f[z][v] = min(f[z][v], d[z] + f[w][v] + mny[w]);

            for (int x : des[L])
                mny[x] = inf;

            for  ( auto  [ x , y ]  : vec [ L ] ) 
                mny [ x ]  =  min ( mny [ x ] , f [ x ] [ y ]  + d [ z ]  *  ( dep [ y ]  - dep [ z ] ) ) ;

            for (int w : des[R])
                mnx[w] = inf;

            for (int x : des[L])
                for (int w : des[R])
                    mnx[w] = min(mnx[w], d[x] * (dep[w] - dep[z]) + mny[x]);

            for (auto [w, u] : vec[R])
                f[u][z] = min(f[u][z], f[u][w] + mnx[w] + d[u]);

            //
            //          for(auto [w,u]:vec[R])
            //              for(auto [x,y]:vec[L])
            //                  f[u][z] = min(f[u][z],f[u][w]+d[x]*(dep[w]-dep[z])+f[x][y]+d[z]*(dep[y]-dep[z])+d[u]);


            for (int u : des[L])
                mnw[u] = inf;

            for (auto [u, w] : vec[L])
                mnw[u] = min(mnw[u], f[u][w] + d[z] * (dep[w] - dep[z]));

            for (int v : des[R])
                mnx[v] = inf;

            for  ( auto  [ x , v ]  : vec [ R ] ) 
                mnx [ v ]  =  min ( mnx [ v ] , f [ x ] [ v ] ) ;

            for (int u : des[L])
                for (int v : des[R])
                    f[u][v] = min(f[u][v], d[u] + mnw[u] + mnx[v]);
        }
    }
}
char _ed;
int main() {
    read(n);

    for (int i = 1; i <= n; ++i)
        read(d[i]);

    for (int i = 2; i <= n; ++i)
        read(fa[i]), swap(c[fa[i]][0], c[fa[i]][1]), c[fa[i]][0] = i;

    for (int i = 1; i <= n; ++i) {
        int x = i;
        vst[0] = i;

        while (x)
            dfs(x, i, vec[x]), des[x].push_back(i), x = fa[x];
    }

    memset(f, 0x3f, sizeof(f));
    dfs(1);
    ll ans = inf;

    for (int i = 1; i <= n; ++i)
        ans = min(ans, f[i][1] - d[i]);

    print(ans);
}