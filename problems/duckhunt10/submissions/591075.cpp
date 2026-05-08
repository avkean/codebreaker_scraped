#include <bits/stdc++.h>
 
using namespace std;
 
typedef long long LL;
 
const LL oo = 1000000000000000000;
 
const int N = 200005;
 
map<LL,LL> slope[N];
int cnt_slope = 0;
int vt[N];
LL val[N], sum_slope[N];
vector<pair<int,int>> ds[N];
int pa[N], cost[N], tr[N];
LL d[N], le[N], ri[N], dist[N];
 
void maketree(int u) {
 
    val[u] = sum_slope[u] = 0;
 
    for (auto &p : ds[u]) {
        if (pa[u] == p.first) continue;
        pa[p.first] = u;
        d[p.first] = d[u] + dist[p.second];
        tr[p.first] = p.second;
        maketree(p.first);
        sum_slope[u] += sum_slope[p.first];
        val[u] += val[p.first];
        if (slope[vt[u]].size() < slope[vt[p.first]].size()) swap(vt[u], vt[p.first]);
        for (auto &v : slope[vt[p.first]]) {
            slope[vt[u]][v.first] += v.second;
        }
        slope[vt[p.first]].clear();
    }
 
    if (pa[u] > 0) {
        if (val[u] == 0) {
            val[u] = d[u] * LL(cost[tr[u]]);
            slope[vt[u]][0] = -cost[tr[u]];
            slope[vt[u]][d[u]] = 2*cost[tr[u]];
 
            le[u] = ri[u] = d[u];
            sum_slope[u] = cost[tr[u]];
        }
        else {
            le[u] = -oo; ri[u] = oo;
 
            // add edge
            LL cur_slope = 0;
            LL cur_val = val[u];
            LL last = 0;
            auto it = slope[vt[u]].begin();
            while (it != slope[vt[u]].end()) {
                cur_val += cur_slope * (it->first - last);
                last = it->first;
                cur_slope += it->second;
                if (cur_slope <= -cost[tr[u]]) {
                    auto dexoa = it;
                    it++;
                    slope[vt[u]].erase(dexoa);
                }
                else break;
            }
 
            if (it != slope[vt[u]].end() && it->first > 0) {
                val[u] = cur_val + cost[tr[u]] * last;
                it->second = cur_slope - (-cost[tr[u]]);
                slope[vt[u]][0] = -cost[tr[u]];
                le[u] = last;
            }
 
            cur_slope = 0;
            cur_val = val[u];
            last = 0;
            it = slope[vt[u]].begin();
            while (it != slope[vt[u]].end()) {
                cur_val += cur_slope * (it->first - last);
                last = it->first;
                cur_slope += it->second;
                if (cur_slope >= cost[tr[u]]) {
                    break;
                }
                it++;
            }
 
            if (it != slope[vt[u]].end()) {
                LL tmp = it->second - (cur_slope - cost[tr[u]]);
 
                while (it != slope[vt[u]].end()) {
                    auto dexoa = it;
                    it++;
                    slope[vt[u]].erase(dexoa);
                }
 
                slope[vt[u]][last] = tmp;
 
                ri[u] = last;
            }
 
            /*
            if (slope[vt[u]].empty()) return;
 
            cur_slope = sum_slope[u];
            it = --slope[vt[u]].end();
            last = -1;
 
            while (it != slope[vt[u]].end()) {
                if (cur_slope >= cost[tr[u]]) {
                    auto dexoa = it;
                    last = it->first;
                    it--;
                    slope[vt[u]].erase(dexoa);
                }
                else break;
                if (it == slope[vt[u]].end()) break;
                cur_slope -= it->second;
            }
 
            if (it != slope[vt[u]].end() && last >= 0) {
                sum_slope[u] = cost[tr[u]];
                LL tmp = cost[tr[u]] - cur_slope;
                slope[vt[u]][last] = tmp;
                ri[u] = last;
            }
            */
        }
    }
}
 
void calc(int u, LL val) {
    if (pa[u] > 0) {
        if (val > ri[u]) {
            dist[tr[u]] += val - ri[u];
            val = ri[u];
        }
        else if (val < le[u]) {
            dist[tr[u]] += val - le[u];
            val = le[u];
        }
    }
 
    for (auto &p : ds[u]) {
        if (p.first == pa[u]) continue;
        calc(p.first, val);
    }
}
 
void solve() {
    int n;
    scanf("%d", &n);
 
    for (int i = 1; i <= n; i++) ds[i].clear();
 
    for (int i = 1; i < n; i++) {
        int u, v;
        scanf("%d%d%lld%d", &u, &v, dist+i, cost+i);
        ds[u].push_back({v,i});
        ds[v].push_back({u,i});
    }
 
    for (int i = 1; i <= n; i++) {
        pa[i] = 0;
        vt[i] = i;
        slope[i].clear();
    }
 
    d[1] = 0;
 
    maketree(1);
 
    if (slope[vt[1]].empty()) {
        printf("0\n");
        return;
    }
 
    LL cur_val = val[1];
    LL cur_slope = 0;
    LL last = 0;
    auto it = slope[vt[1]].begin();
 
    while (it != slope[vt[1]].end()) {
        cur_val += cur_slope * (it->first - last);
        last = it->first;
 
        if (cur_slope <= 0 && cur_slope + it->second >= 0) break;
        cur_slope += it->second;
        it++;
    }
 
    printf("%lld\n", cur_val);
 
    calc(1,last);
 
    for (int i = 1; i < n; i++) printf("%lld\n", dist[i]);
}
 
int main() {
    int ct = 1;
 
    while (ct--) {
        solve();
    }
 
    return 0;
}
