#include <set>
#include <iostream>
#include <cstdio>
#include <algorithm>
#include <queue>
using namespace std;
#define fo(i,a,b) for(int i=a;i<=b;++i)
#define fod(i,a,b) for(int i=a;i>=b;--i)
#define pa pair<int,int>
#define mp make_pair
#define LL long long
const int Mxdt = 100000;
inline char gc() {
    static char buf[Mxdt], *p1 = buf, *p2 = buf;
    return p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, Mxdt, stdin), p1 == p2) ? EOF : *p1++;
}
inline int read() {
    int t = 0, f = 0;
    char v = gc();

    while (v < '0')
        f |= (v == '-'), v = gc();

    while (v >= '0')
        t = (t << 3) + (t << 1) + v - 48, v = gc();

    return f ? -t : t;
}
std::priority_queue<pa> c, d, e, f, g;
int t, n, K, L;
int a[200011], b[200011], bz[200011];
LL ans = 0;
void qc() {
    while (bz[c.top().second]) {
        c.pop();
    }

    while (bz[d.top().second]) {
        d.pop();
    }

    while (bz[e.top().second]) {
        e.pop();
    }
}
void qin() {
    while (c.size())
        c.pop();

    while (e.size())
        e.pop();

    while (d.size())
        d.pop();

    while (f.size())
        f.pop();

    while (g.size())
        g.pop();
}
int u[6];
bool cmp(int x, int y) {
    if ((u[x] > u[y]) || ((x == 5 || y == 1) && u[x] == u[y]))
        return 1;

    return 0;
}
int main() {
    t = read();

    while (t) {
        --t;
        n = read();
        K = read();
        L = read();
        ans = 0;
        qin();
        c.push(mp(0, 0)), d.push(mp(0, 0)), e.push(mp(0, 0)), f.push(mp(0, 0)), g.push(mp(0, 0));
        fo(i, 1, n) {
            bz[i] = 0;
            a[i] = read();
            c.push(mp(a[i], i));
        }
        fo(i, 1, n) {
            b[i] = read();
            d.push(mp(b[i], i));
            e.push(mp(a[i] + b[i], i));
        }

        while (K) {
            qc();
            u[1] = c.top().first + d.top().first;
            u[2] = e.top().first;
            u[3] = f.top().first + d.top().first;
            u[4] = g.top().first + c.top().first;
            u[5] = f.top().first + g.top().first;
            int v[6];
            fo(i, 1, 5)v[i] = i;

            if (K == L) {
                u[1] = 0;
            }

            sort(v + 1, v + 5 + 1, cmp);
            ans += u[v[1]];

            if (v[1] == 2) {
                --L;
                --K;
                int w = e.top().second;
                bz[w] = 1;
            }

            if (v[1] == 5) {
                --K;
                L -= 2;
                f.pop();
                g.pop();
            }

            if (v[1] == 1) {
                --K;
                int w = c.top().second, w2 = d.top().second;
                bz[w] = bz[w2] = 1;
                f.push(mp(a[w2], w2));
                g.push(mp(b[w], w));
            }

            if (v[1] == 3) {
                --K, --L;
                int w2 = d.top().second;
                f.pop();
                bz[w2] = 1;
                f.push(mp(a[w2], w2));
            }

            if (v[1] == 4) {
                --K, --L;
                int w = c.top().second;
                g.pop();
                bz[w] = 1;
                g.push(mp(b[w], w));
            }
        }

        printf("%lld\n", ans);
    }

    return 0;
}