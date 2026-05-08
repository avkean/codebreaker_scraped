#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ui unsigned int
#define ull unsigned ll
#define pii pair<int,int>
#define mp make_pair
#define X first
#define Y second
#define vi vector<int>
#define pb push_back
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,b,a) for(int i=(b);i>=(a);--i)
#define rep0(i,a,b) for(int i=(a);i<(b);++i)
#define fore(i,a) for(int i=0;i<(a).size();++i)
#define gc getchar
inline ll rd() {
    ll x = 0;
    char c = gc();

    while (!isdigit(c))
        c = gc();

    while (isdigit(c))
        x = x * 10 + c - 48, c = gc();

    return x;
}
const int N = 1000005;
const ll inf = 1000000000000000050ll;
struct C {
    ll v;
    C() {} C(ll x): v(x) {}
};
inline C operator+(const C &a, const C &b) {
    return min(a.v + b.v, inf);
}
inline C operator*(const C &a, const C &b) {
    return !b.v || a.v <= inf / b.v ? a.v * b.v : inf;
}
struct V {
    C v0, v1;
    inline V s() {
        return {v0 + v1, v0};
    }
} ov = (V) {
    1, 1
};
inline V operator*(const V &a, const V &b) {
    return (V) {
        a.v0 *b.v0, a.v1 *b.v1
    };
}
struct mat {
    C a00, a01, a10, a11;
    inline V mtv() {
        return {a00, a10};
    }
} om = (mat) {
    1, 0, 0, 1
};
inline mat operator*(const mat &a, const mat &b) {
    return (mat) {
        a.a00 *b.a00 + a.a01 *b.a10, a.a00 *b.a01 + a.a01 *b.a11, a.a10 *b.a00 + a.a11 *b.a10,
              a.a10 *b.a01 + a.a11 *b.a11
    };
}
inline mat operator*(const mat &a, const V &b) {
    return (mat) {
        a.a00 *b.v0, a.a01 *b.v0, a.a10 *b.v1, a.a11 *b.v1
    };
}
const mat M[3] = {(mat){1, 1, 0, 0}, (mat){0, 0, 1, 0}, (mat) {
    1, 1, 1, 0
}
                 };
int t1, t2;
V T1[N * 5];
mat T2[N * 5];
struct seg1 {
    int m;
    V *T;
    inline void init(int n) {
        m = 2;

        while (m < n)
            m <<= 1;

        T = T1 + t1;
        t1 += m * 2;
        rep0(i, n, m)T[m + i] = ov;
    }
    inline void gt(int x, const V &v) {
        x += m;
        T[x] = v;
    }
    inline void build() {
        per(x, m - 1, 1)T[x] = T[x << 1] * T[x << 1 | 1];
    }
    inline void upd(int x, const V &v) {
        x += m;
        T[x] = v;

        for (x >>= 1; x; x >>= 1)
            T[x] = T[x << 1] * T[x << 1 | 1];
    }
} VT[N];
struct seg2 {
    int m;
    mat *T;
    inline void init(int n) {
        m = 2;

        while (m < n)
            m <<= 1;

        T = T2 + t2;
        t2 += m * 2;
        rep0(i, n, m)T[m + i] = om;
    }
    inline void gt(int x, const mat &v) {
        x += m;
        T[x] = v;
    }
    inline void build() {
        per(x, m - 1, 1)T[x] = T[x << 1] * T[x << 1 | 1];
    }
    inline void upd(int x, const mat &v) {
        x += m;
        T[x] = v;

        for (x >>= 1; x; x >>= 1)
            T[x] = T[x << 1] * T[x << 1 | 1];
    }
} MT[N];
int eu[N], o[N], fa[N], sz[N], hs[N], tp[N], p1[N], p2[N];
vi G[N];
void dfs1(int x, int p) {
    fa[x] = p;
    sz[x] = 1;
    hs[x] = -1;

    for (int y : G[x])
        if (y != p) {
            dfs1(y, x);
            sz[x] += sz[y];

            if (hs[x] == -1 || sz[y] > sz[hs[x]])
                hs[x] = y;
        }
}
void dfs2(int x, int p, int t) {
    //  cout<<x<<" "<<p<<" "<<t<<endl;
    tp[x] = p;
    p1[x] = t;
    int m = 0;

    if (~hs[x])
        dfs2(hs[x], p, t + 1);
    else
        MT[p].init(t + 1);

    for (int y : G[x])
        if (y != fa[x] && y != hs[x])
            dfs2(y, y, 0), p2[y] = m++;

    VT[x].init(m);

    for (int y : G[x])
        if (y != fa[x] && y != hs[x])
            VT[x].gt(p2[y], MT[y].T[1].mtv().s());

    VT[x].build();
    MT[p].gt(t, M[o[x]]*VT[x].T[1]);

    if (x == p)
        MT[x].build();

    //  cout<<x<<" "<<o[x]<<"vt"<<VT[x].T[1].v0.v<<" "<<VT[x].T[1].v1.v<<endl;
    //  if(x==p)cout<<x<<" x "<<MT[x].T[1].mtv().s().v0.v<<endl;
}
inline void upd(int x, int t) {
    o[x] = t;

    while (~x) {
        MT[tp[x]].upd(p1[x], M[o[x]]*VT[x].T[1]);
        int y = fa[tp[x]];

        if (~y)
            VT[y].upd(p2[tp[x]], MT[tp[x]].T[1].mtv().s());

        x = y;
    }
}
inline ll calc() {
    return MT[0].T[1].mtv().s().v0.v;
}
int main() {
    int n, c, p = -1;
    ll k;
    n = rd();
    k = rd();
    rep0(i, 1, n)eu[i] = rd();
    rep0(i, 1, n) {
        int u = eu[i], v = rd();
        G[u].pb(v);
        G[v].pb(u);
    }
    c = rd();
    rep(i, 1, c) {
        int x = rd();
        o[x] = 1;
        p = max(p, x);
    }
    rep0(i, p + 1, n)o[i] = 2;
    dfs1(0, -1);
    dfs2(0, 0, 0);
    ll t = calc() - 1;

    if (t < k) {
        k -= t;

        while (p >= 0) {
            if (o[p]) {
                upd(p, 0);
                t = calc() - 1;

                if (t < k)
                    k -= t;
                else
                    break;
            }

            upd(p, 2);
            p--;
        }

        if (p < 0)
            return 0;
    }

    while (k && ++p < n) {
        upd(p, 1);
        t = calc();

        if (t < k)
            upd(p, 0), k -= t;
        else if (t)
            k--;
    }

    if (!k)
        rep(i, 0, p)if (o[i])
            printf("%d ", i);

    return 0;
}