#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF 1000000000000000000
#define MOD 998244353

struct node {
    int s, e, m, lz;
    pair<int, int> v;
    node *l, *r;
    node(int _s, int _e) {
        s = _s, e = _e, m = (s+e)/2, v = {0, e-s+1}, lz = 0;
        if(s != e) {
            l = new node(s, m);
            r = new node(m+1, e);
        }
    }
    void prop() {
        if(lz == 0) return;
        v.first += lz;
        if(s != e) {
            l->lz += lz;
            r->lz += lz;
        }
        lz = 0;
    }
    void radd(int x, int y, int val) {
        prop();
        if(x <= s && e <= y) {lz += val; return;}
        else if(x > m) r->radd(x, y, val);
        else if(y <= m) l->radd(x, y, val);
        else l->radd(x, y, val), r->radd(x, y, val);
        l->prop(); r->prop();
        if(l->v.first == r->v.first) v = {l->v.first, l->v.second+r->v.second};
        else v = min(l->v, r->v);
    }
    pair<int, int> rmin(int x, int y) {
        if(x <= s && e <= y) return v;
        else if(x > m) return r->rmin(x, y);
        else if(y <= m) return l->rmin(x, y);
        else {
            pair<int, int> t1 = l->rmin(x, y);
            pair<int, int> t2 = r->rmin(x, y);
            if(t1.first == t2.first) return {t1.first, t1.second+t2.second};
            else return min(t1, t2);
        }
    }
} *root;

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int n, q, x, y;
    cin >> n >> q; q--;
    int a[n], pref[n];
    for(int i = 0; i < n; i++) cin >> a[i];
    pref[0] = a[0];
    for(int i = 1; i < n; i++) pref[i] = pref[i-1]+a[i];
    root = new node(0, n-1);
    for(int i = 0; i < n; i++) root->radd(i, i, pref[i]-(i+1)*(i+2)/2);
    cout << root->rmin(0, n-1).second << '\n';
    while(q--) {
        cin >> x >> y;
        x--; y--;
        int tmp = a[x];
        root->radd(x, n-1, a[y]-a[x]);
        a[x] = a[y];
        root->radd(y, n-1, tmp-a[y]);
        a[y] = tmp;
        cout << root->rmin(0, n-1).second << '\n';
    }
}
