#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MAXN = 150005;

struct Node {
    int l, r, p;
    int sz, vir;
} t[MAXN];

int out_edge[MAXN];
int cycle_node[MAXN];

inline void pull(int x) {
    t[x].sz = t[t[x].l].sz + t[t[x].r].sz + t[x].vir + 1;
}

inline bool is_root(int x) {
    return t[t[x].p].l != x && t[t[x].p].r != x;
}

void rotate(int x) {
    int y = t[x].p, z = t[y].p;
    int k = (t[y].r == x);
    if (!is_root(y)) {
        if (t[z].l == y) t[z].l = x;
        else t[z].r = x;
    }
    t[x].p = z;
    if (k == 0) {
        t[y].l = t[x].r;
        if (t[x].r) t[t[x].r].p = y;
        t[x].r = y;
    } else {
        t[y].r = t[x].l;
        if (t[x].l) t[t[x].l].p = y;
        t[x].l = y;
    }
    t[y].p = x;
    pull(y);
    pull(x);
}

void splay(int x) {
    while (!is_root(x)) {
        int y = t[x].p, z = t[y].p;
        if (!is_root(y)) {
            ((t[y].l == x) ^ (t[z].l == y)) ? rotate(x) : rotate(y);
        }
        rotate(x);
    }
}

int access(int x) {
    int y = 0;
    for (; x; y = x, x = t[x].p) {
        splay(x);
        t[x].vir += t[t[x].r].sz;
        t[x].vir -= t[y].sz;
        t[x].r = y;
        pull(x);
    }
    return y;
}

int get_root(int x) {
    access(x); splay(x);
    while (t[x].l) x = t[x].l;
    splay(x);
    return x;
}

int get_sz(int R) {
    access(R); splay(R);
    return t[R].sz;
}

bool is_active_comp[MAXN];
int active_sz[MAXN];
int active_type[MAXN];
ll cnt[3][MAXN]; 

void deactivate(int R, int d) {
    if (!is_active_comp[R]) return;
    is_active_comp[R] = false;
    cnt[active_type[R]][active_sz[R]] += d;
}

void activate(int R, int d) {
    if (is_active_comp[R]) return;
    is_active_comp[R] = true;
    active_sz[R] = get_sz(R);
    active_type[R] = (cycle_node[R] != 0) ? 2 : 1;
    cnt[active_type[R]][active_sz[R]] -= d;
}

void add_edge(int u, int v, int d) {
    int ru = get_root(u);
    int rv = get_root(v);
    deactivate(ru, d);
    if (ru != rv) deactivate(rv, d);

    out_edge[u] = v;
    if (ru == rv) {
        cycle_node[ru] = u;
        activate(ru, d);
    } else {
        access(u); splay(u);
        access(v); splay(v);
        t[u].p = v;
        t[v].vir += t[u].sz;
        pull(v);
        cycle_node[u] = 0; 
        activate(rv, d); 
    }
}

void remove_edge(int u, int d) {
    int v = out_edge[u];
    int ru = get_root(u);
    deactivate(ru, d);

    out_edge[u] = 0;
    int B = cycle_node[ru];

    if (B == u) {
        cycle_node[ru] = 0;
        activate(ru, d);
    } else {
        access(u); splay(u);
        int left_child = t[u].l;
        t[left_child].p = 0;
        t[u].l = 0;
        pull(u);

        int rv = get_root(v);

        if (B != 0) {
            int rB = get_root(B);
            int rOutB = get_root(out_edge[B]);
            if (rB != rOutB) {
                cycle_node[rB] = 0;
                cycle_node[rOutB] = 0;
                access(B); splay(B);
                access(out_edge[B]); splay(out_edge[B]);
                t[B].p = out_edge[B];
                t[out_edge[B]].vir += t[B].sz;
                pull(out_edge[B]);

                int new_root = get_root(out_edge[B]);
                activate(new_root, d);
            } else {
                cycle_node[rB] = B;
                activate(rB, d);
                int other = (rB == u) ? rv : u;
                cycle_node[other] = 0;
                activate(other, d);
            }
        } else {
            cycle_node[u] = 0;
            cycle_node[rv] = 0;
            activate(u, d);
            activate(rv, d);
        }
    }
}

vector<pair<int, int>> add_ev[MAXN];
vector<int> del_ev[MAXN];

ll pref_count1[MAXN], pref_val1[MAXN];
ll pref_count2[MAXN], pref_val2[MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    ll k_limit;
    if (!(cin >> n >> m >> k_limit)) return 0;

    for (int i = 1; i <= n; ++i) {
        t[i].l = t[i].r = t[i].p = 0;
        t[i].sz = 1; t[i].vir = 0;
        out_edge[i] = 0;
        cycle_node[i] = 0;
        is_active_comp[i] = false;
    }
    t[0].sz = t[0].vir = t[0].l = t[0].r = t[0].p = 0;

    for (int i = 0; i < m; ++i) {
        int u, v, a, b;
        cin >> u >> v >> a >> b;
        add_ev[a].push_back({u, v});
        del_ev[b + 1].push_back(u);
    }

    for (int i = 1; i <= n; ++i) activate(i, 1);

    ll base_utility = 0;

    for (int d = 1; d <= n; ++d) {
        for (int u : del_ev[d]) remove_edge(u, d);
        for (auto& ev : add_ev[d]) add_edge(ev.first, ev.second, d);

        int R = get_root(d);
        int B = cycle_node[R];
        int S_d = 0;
        
        if (B != 0) {
            access(out_edge[B]);
            int lca = access(d);
            if (lca == d) {
                S_d = get_sz(R);
            } else {
                access(d); splay(d);
                S_d = t[d].vir + 1;
            }
        } else {
            access(d); splay(d);
            S_d = t[d].vir + 1;
        }

        base_utility += S_d;

        int comp_sz = get_sz(R);
        int comp_type = (B != 0) ? 2 : 1;

        cnt[comp_type][comp_sz]--;
        if (comp_sz - S_d > 0) {
            cnt[comp_type][comp_sz - S_d]++;
        }
    }

    for (int i = 1; i <= n; ++i) {
        if (is_active_comp[i]) deactivate(i, n + 1);
    }

    for (int v = n; v >= 1; --v) {
        pref_count1[v] = pref_count1[v + 1] + cnt[1][v];
        pref_val1[v] = pref_val1[v + 1] + cnt[1][v] * v;
        pref_count2[v] = pref_count2[v + 1] + cnt[2][v];
        pref_val2[v] = pref_val2[v + 1] + cnt[2][v] * v;
    }

    ll count1_total = pref_count1[1];
    ll count2_total = pref_count2[1];

    auto val1 = [&](ll c) -> ll {
        if (c <= 0) return 0;
        if (c >= count1_total) return pref_val1[1];
        int L = 1, R = n, best_v = 1;
        while (L <= R) {
            int mid = L + (R - L) / 2;
            if (pref_count1[mid] >= c) {
                best_v = mid;
                L = mid + 1;
            } else {
                R = mid - 1;
            }
        }
        return pref_val1[best_v + 1] + (c - pref_count1[best_v + 1]) * best_v;
    };

    auto val2 = [&](ll c) -> ll {
        if (c <= 0) return 0;
        if (c >= count2_total) return pref_val2[1];
        int L = 1, R = n, best_v = 1;
        while (L <= R) {
            int mid = L + (R - L) / 2;
            if (pref_count2[mid] >= c) {
                best_v = mid;
                L = mid + 1;
            } else {
                R = mid - 1;
            }
        }
        return pref_val2[best_v + 1] + (c - pref_count2[best_v + 1]) * best_v;
    };

    auto get_val = [&](ll c2) -> ll {
        ll rem_k = k_limit - 2 * c2;
        ll c1 = min(count1_total, rem_k);
        return val2(c2) + val1(c1);
    };

    ll max_c2 = min((ll)count2_total, k_limit / 2);
    ll L = 0, R = max_c2;
    while (R - L > 2) {
        ll m1 = L + (R - L) / 3;
        ll m2 = R - (R - L) / 3;
        if (get_val(m1) < get_val(m2)) L = m1;
        else R = m2;
    }

    ll best_ans = 0;
    for (ll i = L; i <= R; ++i) best_ans = max(best_ans, get_val(i));

    cout << min((ll)n * n, base_utility + best_ans) << '\n';
    return 0;
}