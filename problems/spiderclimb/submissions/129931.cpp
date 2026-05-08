#include <bits/stdc++.h>
using namespace std;

typedef long long LL;

const int N = 200000;
const LL INF = (1LL << 60) - 1;

struct line {
    LL k, b;
    line(LL K = 0, LL B = 0) {
        k = K;
        b = B;
    }
    LL y(LL x) {
        return k * x + b;
    }
    bool operator < (const line &p)const {
        return k > p.k || k == p.k && b > p.b;
    }
};

int n, m, cq, a[N + 9];
struct side {
    int y, next;
    LL v;
} e[N * 2 + 9];
int lin[N + 9], cs;

void Ins(int x, int y, LL v) {
    e[++cs].y = y;
    e[cs].v = v;
    e[cs].next = lin[x];
    lin[x] = cs;
}
void Ins2(int x, int y, LL v) {
    Ins(x, y, v);
    Ins(y, x, v);
}

struct question {
    int x, y, z, id, lca;
    question(int X = 0, int Y = 0, int Z = 0, int Id = 0) {
        x = X;
        y = Y;
        z = Z;
        id = Id;
    }
} q[N + 9];

void into() {
    scanf("%d%d%d", &n, &m, &cq);

    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);

    for (int i = 1; i < n; ++i) {
        int x, y;
        LL v;
        scanf("%d%d%lld", &x, &y, &v);
        Ins2(x, y, v);
    }

    for (int i = 1; i <= cq; ++i) {
        LL x, y;
        scanf("%lld%lld", &x, &y);
        q[i] = question((x - 1) % n + 1, (y - 1) % n + 1, abs((x - 1) / n - (y - 1) / n), i);
    }
}

int fa[N + 9], son[N + 9], dep[N + 9], siz[N + 9], top[N + 9];
int ld[N + 9], rd[N + 9], co;
LL dis[N + 9];

void Dfs_ord0(int k, int fat, LL v) {
    fa[k] = fat;
    dep[k] = dep[fat] + 1;
    dis[k] = dis[fat] + v;
    siz[k] = 1;

    for (int i = lin[k]; i; i = e[i].next)
        if (e[i].y != fat) {
            Dfs_ord0(e[i].y, k, e[i].v);
            siz[k] += siz[e[i].y];

            if (siz[e[i].y] > siz[son[k]])
                son[k] = e[i].y;
        }
}

void Dfs_ord1(int k, int t) {
    top[k] = t;
    ld[k] = ++co;

    if (son[k])
        Dfs_ord1(son[k], t);

    for (int i = lin[k]; i; i = e[i].next)
        if (e[i].y != fa[k] && e[i].y != son[k])
            Dfs_ord1(e[i].y, e[i].y);

    rd[k] = co;
}

int Query_lca(int x, int y) {
    for (; top[x] != top[y]; x = fa[top[x]])
        if (dep[top[x]] < dep[top[y]])
            swap(x, y);

    return dep[x] < dep[y] ? x : y;
}

LL Query_dis(int x, int y) {
    return dis[x] + dis[y] - 2 * dis[Query_lca(x, y)];
}

struct convex_hull {

    int n;
    struct tree {
        vector<line>a;
        int p;
    } tr[N * 4 + 9];

    void Convex(vector<line> &a) {
        int n = a.size(), ca = 0;
        auto Check = [&](line x, line y, line z) {
            return (__int128)(y.b - x.b) * (z.k - y.k) <= (__int128)(z.b - y.b) * (y.k - x.k);
        };

        for (int i = 0; i < n; ++i) {
            for (; ca >= 1 && a[ca - 1].k == a[i].k; --ca);

            for (; ca >= 1 && a[ca - 1].b >= a[i].b; --ca);

            for (; ca >= 2 && Check(a[ca - 2], a[ca - 1], a[i]); --ca);

            a[ca++] = a[i];
        }

        a.resize(ca);
    }

    void Pushup(int k) {
        auto &x = tr[k << 1].a, &y = tr[k << 1 | 1].a, &z = tr[k].a;
        z.resize(x.size() + y.size());
        merge(x.begin(), x.end(), y.begin(), y.end(), z.begin());
        Convex(z);
    }

    void Build(vector<vector<line>> &a, int l, int r, int k) {
        tr[k].p = 0;

        if (l == r) {
            sort(a[l].begin(), a[l].end());
            tr[k].a = a[l];
            Convex(tr[k].a);
            return;
        }

        int mid = l + r >> 1;
        Build(a, l, mid, k << 1);
        Build(a, mid + 1, r, k << 1 | 1);
        Pushup(k);
    }

    LL Query(int L, int R, LL x, int l, int r, int k) {
        if (L <= l && R >= r) {
            auto &[a, p] = tr[k];

            for (; p + 1 < a.size() && a[p + 1].y(x) < a[p].y(x); ++p);

            return a[p].y(x);
        }

        int mid = l + r >> 1;
        LL res = INF;

        if (L <= mid)
            res = min(res, Query(L, R, x, l, mid, k << 1));

        if (R > mid)
            res = min(res, Query(L, R, x, mid + 1, r, k << 1 | 1));

        return res;
    }

    void Build(vector<vector<line>> &a) {
        Build(a, 0, (n = a.size()) - 1, 1);
    }
    LL Query(int l, int r, LL x) {
        return Query(l, r, x, 0, n - 1, 1);
    }

} ds;

struct chain {
    int x, y, id;
    chain(int X = 0, int Y = 0, int Id = 0) {
        x = X;
        y = Y;
        id = Id;
    }
};
vector<chain>q0[N + 9], q1[N + 9];
LL ans[N + 9];

void Get_q0(int x, int y, int i) {
    for (; top[x] != top[y]; x = fa[top[x]]) {
        ans[q[i].id] = min(ans[q[i].id], ds.Query(ld[x] - 1, rd[x] - 1, q[i].z) - 2 * dis[x]);
        q0[top[x]].emplace_back(top[x], x, i);
    }

    ans[q[i].id] = min(ans[q[i].id], ds.Query(ld[x] - 1, rd[x] - 1, q[i].z) - 2 * dis[x]);
    q0[top[y]].emplace_back(y, x, i);
}

void Get_q1(int x, int y, int i) {
    int k = x;
    x = fa[x];

    for (; top[x] != top[y]; x = fa[top[x]]) {
        ans[q[i].id] = min(ans[q[i].id], ds.Query(ld[x] - 1, rd[x] - 1, q[i].z) + 2 * dis[k] - 4 * dis[x]);
        q1[top[x]].emplace_back(top[x], x, i);
    }

    ans[q[i].id] = min(ans[q[i].id], ds.Query(ld[x] - 1, rd[x] - 1, q[i].z) + 2 * dis[k] - 4 * dis[x]);
    q1[top[y]].emplace_back(y, x, i);
}

void Dfs_d(int k, LL v, vector<line> &d) {
    d.emplace_back(a[k], v);

    for (int i = lin[k]; i; i = e[i].next)
        if (e[i].y != fa[k])
            Dfs_d(e[i].y, v + 2 * e[i].v, d);
}

void Get_ans0(int t) {
    vector<vector<line>>d;

    for (int k = t; k; k = son[k]) {
        d.push_back(vector<line>(1, line(a[k], 0)));

        for (int i = lin[k]; i; i = e[i].next)
            if (e[i].y != fa[k] && e[i].y != son[k])
                Dfs_d(e[i].y, 2 * e[i].v, d.back());
    }

    ds.Build(d);

    for (auto [x, y, i] : q0[t])
        ans[q[i].id] = min(ans[q[i].id], ds.Query(ld[x] - ld[t], ld[y] - ld[t], q[i].z));
}

void Get_ans1(int t) {
    vector<vector<line>>d;

    for (int k = t; k; k = son[k]) {
        d.push_back(vector<line>(1, line(a[k], -2 * dis[k])));

        for (int i = lin[k]; i; i = e[i].next)
            if (e[i].y != fa[k] && e[i].y != son[k])
                Dfs_d(e[i].y, 2 * e[i].v - 2 * dis[k], d.back());
    }

    ds.Build(d);

    for (auto [x, y, i] : q1[t])
        ans[q[i].id] = min(ans[q[i].id], 2 * dis[q[i].lca] + ds.Query(ld[x] - ld[t], ld[y] - ld[t], q[i].z));
}

void Get_ans() {
    sort(q + 1, q + cq + 1, [&](const question & a, const question & b) {
        return a.z < b.z;
    });

    for (int i = 1; i <= cq; ++i) {
        ans[i] = INF;
        q[i].lca = Query_lca(q[i].x, q[i].y);
    }

    vector<vector<line>>d(n);

    for (int i = 1; i <= n; ++i)
        d[ld[i] - 1] = vector<line>(1, line(a[i], 2 * dis[i]));

    ds.Build(d);

    for (int i = 1; i <= cq; ++i) {
        auto [x, y, z, id, lca] = q[i];
        Get_q0(x, lca, i);
        Get_q0(y, lca, i);

        if (fa[lca])
            Get_q1(lca, 1, i);
    }

    for (int i = 1; i <= n; ++i)
        if (top[i] == i) {
            Get_ans0(i);
            Get_ans1(i);
        }

    for (int i = 1; i <= cq; ++i)
        ans[q[i].id] += Query_dis(q[i].x, q[i].y);
}

void work() {
    Dfs_ord0(1, 0, 0);
    Dfs_ord1(1, 1);
    Get_ans();
}

void outo() {
    for (int i = 1; i <= cq; ++i)
        printf("%lld\n", ans[i]);

    for (int i = 1; i <= n; ++i) {
        lin[i] = son[i] = 0;
        q0[i].clear();
        q1[i].clear();
    }

    cs = co = 0;
}

int main() {
    into();
    work();
    outo();
    return 0;
}
