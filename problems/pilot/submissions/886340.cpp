#include <bits/stdc++.h>
using namespace std;

#define int long long
void fastio() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
}

struct ufds {
    vector<int> rep, sz;
    int ans;
    ufds(int n) {
        rep.resize(n);
        sz.resize(n, 1);
        ans = 0;
        for (int i = 0; i < n; i++) rep[i] = i;
    }
    int calc(int n) {
        return (n*(n+1))/2;
    }
    int find(int a) {
        if (a == rep[a]) return a;
        return rep[a] = find(rep[a]);
    }
    void merge(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a,b);
        ans -= calc(sz[a]);
        ans -= calc(sz[b]);
        sz[a] += sz[b];
        ans += calc(sz[a]);
        rep[b] = a;
    }
};

int32_t main() {
    fastio();
    int n, q; cin >> n >> q;
    vector<pair<int,int>> h(n);
    for (int i = 0; i < n; i++) {cin >> h[i].first; h[i].second = i;}
    vector<pair<int, int>> qry(q);
    for (int i = 0; i < q; i++) {cin >> qry[i].first; qry[i].second = i;}
    
    sort(h.begin(), h.end());
    sort(qry.begin(), qry.end());
    
    ufds dsu(n);
    vector<bool> above(n, 0);
    vector<int> v(q);
    int j = 0;
    for (int i = 0; i < q; i++) {
        int qidx = qry[i].second;
        while (j < n and h[j].first <= qry[i].first) {
            int hidx = h[j].second;
            dsu.ans++;
            if (hidx and above[hidx-1]) dsu.merge(hidx, hidx-1);
            if (hidx < n-1 and above[hidx+1]) dsu.merge(hidx, hidx+1);
            above[hidx] = 1;
            j++;
        }
        v[qidx] = dsu.ans;
    }
    for (int i = 0; i < q; i++) cout << v[i] << "\n";
    return 0;
}