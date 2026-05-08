#include <stdio.h>
#include <map>
#include <stdlib.h>
using namespace std;
#define ll long long
#define MS 1000010
int mi[800010], ss[800010], ld[800010];
void pushup(int i) {
    mi[i] = mi[i << 1 | 1];
    ss[i] = ss[i << 1 | 1];

    if (mi[i << 1] < mi[i])
        mi[i] = mi[i << 1], ss[i] = ss[i << 1];
    else if (mi[i << 1] == mi[i])
        ss[i] += ss[i << 1];
}
void pur(int i, int x) {
    ld[i] += x;
    mi[i] += x;
}
void pushd(int i) {
    if (ld[i] == 0)
        return;

    pur(i << 1, ld[i]);
    pur(i << 1 | 1, ld[i]);
    ld[i] = 0;
}
void jianshu(int i, int l, int r) {
    if (l + 1 == r) {
        ss[i] += 1;
        return;
    }

    int m = (l + r) >> 1;
    jianshu(i << 1, l, m);
    jianshu(i << 1 | 1, m, r);
    pushup(i);
}
void add(int i, int l, int r, int L, int R, int x) {
    if (R <= l || r <= L)
        return;

    if (L <= l && r <= R) {
        pur(i, x);
        return;
    }

    int m = (l + r) >> 1;
    pushd(i);
    add(i << 1, l, m, L, R, x);
    add(i << 1 | 1, m, r, L, R, x);
    pushup(i);
}
int count(int i, int l, int r, int L, int R) {
    if (R <= l || r <= L)
        return 0;

    if (L <= l && r <= R)
        return mi[i] == 1 ? ss[i] : 0;

    int m = (l + r) >> 1;
    pushd(i);
    return count(i << 1, l, m, L, R) + count(i << 1 | 1, m, r, L, R);
}
int sz[200010], sw[200010], wz[200010], cd[200010], bh[200010];
bool bk[200010];
int dl[200010], dr[200010];
map<int, ll> qz[200010], bl[200010], br[200010];
map<int, int> mp[200010];
int wl[MS], wr[MS], px[MS], zy[MS], C[200010], N;
ll dp[MS];
int cmp(const void *A, const void *B) {
    int a = *(int *)A, b = *(int *)B;

    if (wr[a] != wr[b])
        return wr[b] - wr[a];

    return wl[a] - wl[b];
}
void add(int i, int x) {
    for (int j = i; j <= N; j += j & (-j)) {
        if (dp[x] > dp[C[j]])
            C[j] = x;
    }
}
int getma(int i) {
    int rt = 0;

    for (int j = i; j > 0; j -= j & (-j)) {
        if (dp[C[j]] > dp[rt])
            rt = C[j];
    }

    return rt;
}
int main() {
    int n, k, m = 0;
    ll ans = 0;
    scanf("%d%d", &n, &k);
    jianshu(1, 1, k + 1);

    for (int i = 1; i <= k; i++) {
        scanf("%d", &sz[i]);
        sw[sz[i]] = i;
        bk[sz[i]] = 1;
    }

    for (int i = 1; i <= k; i++) {
        add(1, 1, k + 1, 1, i + 1, 1);
        int a = sz[i], x = sw[a - 1], y = sw[a + 1];

        if (x && x < i)
            add(1, 1, k + 1, 1, x + 1, -1);

        if (y && y < i)
            add(1, 1, k + 1, 1, y + 1, -1);

        ans += count(1, 1, k + 1, 1, i + 1);
    }

    for (int i = 1; i <= n; i++) {
        if (bk[i]) {
            wz[i] = m;
            continue;
        }

        if (i == 1 || bk[i - 1]) {
            m += 1;
            dl[m] = i;
        }

        wz[i] = m;
        dr[m] = i;
        cd[m] += 1;
    }

    for (int i = 1; i <= m; i++)
        ans += 1ll * cd[i] * (cd[i] + 1) / 2;

    for (int i = 1, s = 0; i <= n; i++) {
        if (bk[i])
            bh[i] = ++s;
    }

    for (int i = k, zx = 1e9, zd = 0; i >= 1; i--) {
        if (sz[i] > zd)
            zd = sz[i];

        if (sz[i] < zx)
            zx = sz[i];

        if (bh[zd] - bh[zx] != k - i)
            continue;

        bool b1 = (zx > 1 && !bk[zx - 1]);
        bool b2 = (zd < n && !bk[zd + 1]);
        int a = wz[zx] + 1, b = wz[zd];
        qz[a][b] += 1;

        if (b1 && !b2) {
            qz[a - 1][b] += 1;
            bl[a][b] += (cd[a - 1] - 1);
        } else if (!b1 && b2) {
            qz[a][b + 1] += 1;
            br[a][b] += (cd[b + 1] - 1);
        } else if (b1 && b2) {
            qz[a - 1][b] += 1;
            qz[a][b + 1] += 1;
            qz[a - 1][b + 1] += 1;
            bl[a][b] += (cd[a - 1] - 1);
            br[a][b] += (cd[b + 1] - 1);
            bl[a][b + 1] += (cd[a - 1] - 1);
            br[a - 1][b] += (cd[b + 1] - 1);
        }
    }

    int S = 0;

    for (int i = 1; i <= m; i++) {
        if (!qz[i].count(i))
            qz[i][i] = 0;

        for (auto it = qz[i].begin(); it != qz[i].end(); it++) {
            int a = it->first;

            if (a >= i && a <= m) {
                mp[i][a] = ++S;
                wl[S] = i;
                wr[S] = a;
            }
        }
    }

    for (int i = 1; i <= S; i++)
        px[i] = i;

    qsort(px + 1, S, sizeof(int), cmp);
    ll mx = 0;
    int mw = -1, lx = 0;
    N = m;

    for (int z = 1; z <= S; z++) {
        int i = px[z], l = wl[i], r = wr[i];

        if (l == 1 && r == m)
            dp[i] = qz[l][r], zy[i] = -1;
        else {
            if (l > 1 && bl[l][r])
                dp[i] = dp[mp[l - 1][r]] + bl[l][r], zy[i] = mp[l - 1][r];

            if (r < m && br[l][r]) {
                ll t = dp[mp[l][r + 1]] + br[l][r];

                if (t > dp[i])
                    dp[i] = t, zy[i] = mp[l][r + 1];
            }

            int t = getma(l);

            if (dp[t] > dp[i])
                dp[i] = dp[t], zy[i] = t;

            dp[i] += qz[l][r];
        }

        add(l, i);

        if (l == r) {
            ll t = dp[i] + bl[l + 1][l];

            if (t > mx)
                mx = t, mw = i, lx = 1;

            t = dp[i] + br[l][l - 1];

            if (t > mx)
                mx = t, mw = i, lx = 0;
        }
    }

    ans += mx;
    printf("%lld\n", ans);

    if (lx == 0) {
        for (int i = dl[wl[mw]]; i <= dr[wl[mw]]; i++)
            sz[++k] = i;
    } else {
        for (int i = dr[wl[mw]]; i >= dl[wl[mw]]; i--)
            sz[++k] = i;
    }

    while (mw != -1) {
        int t = zy[mw];

        if (t == -1)
            break;

        int l = wl[mw], r = wr[mw], a = wl[t], b = wr[t];

        for (int i = l - 1; i >= a; i--) {
            for (int j = dr[i]; j >= dl[i]; j--)
                sz[++k] = j;
        }

        for (int i = r + 1; i <= b; i++) {
            for (int j = dl[i]; j <= dr[i]; j++)
                sz[++k] = j;
        }

        mw = t;
    }

    for (int i = 1; i <= n; i++)
        printf("%d ", sz[i]);

    return 0;
}