#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF 1000000000000000000
#define MOD 998244353

struct node {
    int s, e, m, v;
    node *l, *r;
    node(int _s, int _e) {
        s = _s, e = _e, m = (s+e)/2, v = 0;
        if(s != e) {
            l = new node(s, m);
            r = new node(m+1, e);
        }
    }
    node(node *x) {
        s = x->s, e = x->e, m = x->m, v = x->v;
        l = x->l; r = x->r;
    }
    void update(int x) {
        if(s == e) {v++; return;}
        else if(x > m) {
            r = new node(r);
            r->update(x);
        } else {
            l = new node(l);
            l->update(x);
        }
        v = l->v + r->v;
    }
} *root[200001];

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int n, q, x, y, z;
    cin >> n >> q;
    int a[n+1];
    vector<int> dis;
    for(int i = 1; i <= n; i++) {
        cin >> a[i];
        dis.push_back(a[i]);
    }
    sort(dis.begin(), dis.end());
    dis.erase(unique(dis.begin(), dis.end()), dis.end());
    for(int i = 1; i <= n; i++) a[i] = lower_bound(dis.begin(), dis.end(), a[i])-dis.begin();
    root[0] = new node(0, n-1);
    for(int i = 1; i <= n; i++) {
        root[i] = new node(root[i-1]);
        root[i]->update(a[i]);
    }
    while(q--) {
        cin >> x;
        if(x == 0) {
            cin >> x >> y >> z;
            node *l = root[x-1], *r = root[y];
            while(l->s != l->e) {
                int cnt = r->r->v - l->r->v;
                if(cnt < z) {
                    z -= cnt;
                    l = l->l; r = r->l;
                } else {
                    l = l->r; r = r->r;
                }
            }
            cout << dis[l->s] << '\n';
        } else {
            cin >> x;
            swap(a[x], a[x+1]);
            root[x] = new node(root[x-1]);
            root[x]->update(a[x]);
        }
    }
    
}