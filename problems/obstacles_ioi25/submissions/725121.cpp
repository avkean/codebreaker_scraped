#include <bits/stdc++.h>
#include "obstacles_ioi25.h"

using namespace std;

struct range {
    int h;
    int l;
    int r;
    int idx;

    range(int h, int l, int r, int idx) : h(h), l(l), r(r), idx(idx) {}

    bool operator<(const range& other) const {
        return l < other.l;
    }
};  

struct node {
	int s, e, m, val;
    node *l, *r;
    node(int s, int e) : s(s), e(e), m((s + e) / 2), val(2e9) {
        if (s != e) l = new node(s, m), r = new node(m + 1, e);
    }
    void update(int x, int nv){
        if (s == x && e == x) {
            val = nv;
            return;
        }   
        if (x <= m) l->update(x, nv);
        else r -> update(x, nv);
        val = min(l->val, r->val);
    }
    int query(int x, int y){
    	if (y < x) return 2e9;
        if (s == x && e == y) return val;
        if (y <= m) return l->query(x, y);
        if (x > m) return r->query(x, y);
        return min(l->query(x, m), r->query(m + 1, y));
    }
	
	// returns first index >= x which is <= v
	int lbSearch(int x, int v) {
        if (e < x || val > v) return 2e9;
		if (s == e) return s;
        int tmp = l->lbSearch(x, v);
        if (tmp != 2e9) return tmp;
        return r->lbSearch(x, v);
	}

	// returns first index <= x which is <= v
    int rbSearch(int x, int v) {
        if (s > x || val > v) return -1;
		if (s == e) return s;
        int tmp = r->rbSearch(x, v);
        if (tmp != -1) return tmp;
        return l->rbSearch(x, v);
	}
};

const int maxn = 2e5 + 5;
const int lgn = 19;

vector<range> v;
vector<int> vidx;
int par[maxn][lgn];
int L[maxn][lgn];
int R[maxn][lgn];
int depth[maxn];

void initialize(vector<int> T, vector<int> H) {
    int n = T.size(), m = H.size();

    vector<int> tmax;
    {
        int cmax = -1;
        for (int i = 0; i < n; i++) {
            if (T[i] > cmax) {
                cmax = T[i];
                tmax.push_back(i);
            }
        }
    }

    vector<pair<int, int>> hpair;
    for (int i = 0; i < m; i++) {
        hpair.emplace_back(H[i], i);
    }

    sort(hpair.begin(), hpair.end());

    v.clear();
    v.emplace_back(0, 0, 0, 0);

    vector<int> p;
    p.push_back(0);

    vector<bool> used;
    used.push_back(false);

    vidx.clear();
    vidx.resize(m, 0);

    vector<vector<int>> adj(m + 1);
    {
        int tsz = tmax.size();
        set<range> s;

        int hptr = 0;

        for (int i = 0; i < tsz; i++) {
            int cursz = v.size();
            int h = tmax[i];
            int t = T[h];

            unordered_set<int> del;

            auto add = [&](int x) {
                int l = x, r = x;

                auto it = s.upper_bound(range(0, x, 0, 0));
                if (it != s.begin()) {
                    auto pit = prev(it);
                    if (pit->r == x - 1) {
                        if (pit->idx < cursz) {
                            del.insert(pit->idx);
                        } else {
                            used[pit->idx] = false;
                        }
                        l = pit->l;
                        s.erase(pit);
                    }
                }
                if (it != s.end()) {
                    if (it->l == x + 1) {
                        if (it->idx < cursz) {
                            del.insert(it->idx);
                        } else {
                            used[it->idx] = false;
                        }
                        r = it->r;
                        s.erase(it);
                    }
                }

                v.emplace_back(h, l, r, v.size());
                used.push_back(true);
                p.push_back(0);
                s.insert(v.back());
            };

            while (hptr < m) {
                auto [h1, j] = hpair[hptr];
                if (h1 >= t) break;

                add(j);
                hptr++;
            }

            for (auto idx : del) {
                auto& rng = v[idx];
                auto it = prev(s.upper_bound(range(0, rng.l, 0, 0)));

                p[idx] = it->idx;
                par[idx][0] = it->idx;
                adj[it->idx].push_back(idx);
            }

            if (i == 0) {
                for (auto& rng : s) {
                    for (int j = rng.l; j <= rng.r; j++) {
                        vidx[j] = rng.idx;
                    }
                }
            }
        }

        // cout << "vidx:\n";
        // for (int i = 0; i < m; i++) {
        //     cout << vidx[i] << " ";
        // }
        // cout << endl;

        // cout << "ranges:\n";
        // for (int i = 1; i < v.size(); i++) {
        //     cout << i << " " << p[i] << " " << (int) used[i] << " " << v[i].l << " " << v[i].r << endl;
        // }
        // cout << endl;

        auto dfs = [&](auto& dfs, int x) -> void {
            for (auto it : adj[x]) {
                depth[it] = depth[x] + 1;
                dfs(dfs, it);
            }
        };

        for (auto i = 1; i < v.size(); i++) {
            if (p[i] == 0 && used[i]) {
                dfs(dfs, i);
            }
        }
    }

    node* tnode = new node(0, n - 1);
    node* hnode = new node(0, m - 1);

    for (int i = 0; i < n; i++) {
        tnode->update(i, T[i]);
    }
    for (int i = 0; i < m; i++) {
        hnode->update(i, H[i]);
    }

    for (int i = (int) v.size() - 1; i >= 1; i--) {
        if (!used[i]) continue;

        if (p[i] == 0) {
            L[i][0] = 2e9;
            R[i][0] = -1;
        } else {
            auto& rng = v[i];
            auto& prng = v[p[i]];
            int h = rng.h, l = rng.l, r = rng.r;
            int h1 = prng.h;

            int mint = tnode->query(h + 1, h1 - 1);
            int LL = hnode->lbSearch(l, mint - 1);
            int RR = hnode->rbSearch(r, mint - 1);

            L[i][0] = LL > r ? 2e9 : LL;
            R[i][0] = RR < l ? -1 : RR;
        }

        for (int j = 1; j < lgn; j++) {
            par[i][j] = par[par[i][j - 1]][j - 1];
            L[i][j] = max(L[i][j - 1], L[par[i][j - 1]][j - 1]);
            R[i][j] = min(R[i][j - 1], R[par[i][j - 1]][j - 1]);
        }
    }

    return;
}

int lca(int x, int y) {
    if (depth[x] > depth[y]) swap(x, y);
    for (int i = lgn - 1; i >= 0; i--) {
        if (depth[y] - (1 << i) >= depth[x]) {
            y = par[y][i];
        }
    }

    if (x == y) return x;
    for (int i = lgn - 1; i >= 0; i--) {
        if (par[x][i] != par[y][i]) x = par[x][i], y = par[y][i];
    }

    return par[x][0];
}

bool can_reach(int L1, int R1, int S, int D) {
    if (S > D) swap(S, D);

    int s = vidx[S], d = vidx[D];
    int LCA = lca(s, d);

    if (LCA == 0) return false;
    
    int cmin = 2e9;
    int cmax = -1;
    for (int i = lgn - 1; i >= 0; i--) {
        if (depth[s] - (1 << i) >= depth[LCA]) {
            cmin = min(cmin, R[s][i]);
            s = par[s][i];
        }
        if (depth[d] - (1 << i) >= depth[LCA]) {
            cmax = max(cmax, L[d][i]);
            d = par[d][i];
        }
    }

    return cmin >= L1 && cmax <= R1;
}
