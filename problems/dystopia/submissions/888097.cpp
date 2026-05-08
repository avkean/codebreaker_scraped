#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ii pair<int,int>
#define vi vector<int>
#define vii vector<ii>
#define INF 102345678912345678

int p[200005], r[200005], s[200005];
int pairs[200005] = {};

int fTree[200005] = {};

void upd(int i, int x) {
    while (i < 200005) {
        fTree[i] += x;
        i += (i & -i);
    }
}

int qry(int i) {
    int ans = 0;
    while (i > 0) {
        ans += fTree[i];
        i -= (i & -i);
    }
    return ans;
}

void init(int n) {
    for (int i = 1; i <= n; i++) {
        p[i] = i;
        r[i] = 1;
        s[i] = 1;
    }
}

int f(int x) {
    if (p[x] == x) return x;
    else return p[x] = f(p[x]);
}

void onion(int a, int b, int w) {
    a = f(a);
    b = f(b);
    if (r[a] > r[b]) swap(a,b);
    p[a] = b;
    if (r[a] == r[b]) r[a]++;
    upd(w,s[a] * s[b]);
    s[b] += s[a];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int n, m;
    cin >> n >> m;
    init(n);

    vector<pair<int,ii>> edges;
    int u, v, w;
    for (int i = 1; i < n; i++) {
        cin >> u >> v >> w;
        edges.push_back(make_pair(w,make_pair(u,v)));
    }
    sort(edges.begin(),edges.end());

    for (auto e: edges) {
        onion(e.second.first,e.second.second,e.first);
    }

    int a;
    for (int i = 0; i < m; i++) {
        cin >> a;
        cout << qry(a) << " ";
    }
}
