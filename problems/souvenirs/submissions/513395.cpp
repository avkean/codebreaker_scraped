#include <bits/stdc++.h>
using namespace std;
#define int long long
#define MOD 1000000007
#define INF 1000000000000000000

struct node {
    int s, e, m, v;
    node *l, *r;
    node(int _s, int _e) {
        s = _s, e = _e, m = (s+e)/2, v = INF;
        if(s != e) {
            l = new node(s, m);
            r = new node(m+1, e);
        }
    }
    void update(int x, int val) {
        if(s == e) {v = min(v, val); return;}
        else if(x > m) r->update(x, val);
        else l->update(x, val);
        v = min(l->v, r->v);
    }
    int rmin(int x, int y) {
        if(x <= s && e <= y) return v;
        else if(x > m) return r->rmin(x, y);
        else if(y <= m) return l->rmin(x, y);
        else return min(l->rmin(x, y), r->rmin(x, y));
    }
} *root;

struct node2 {
    int s, e, m, v;
    node2 *l, *r;
    node2(int _s, int _e) {
        s = _s, e = _e, m = (s+e)/2, v = -1;
        if(s != e) {
            l = new node2(s, m);
            r = new node2(m+1, e);
        }
    }
    void update(int x, int val) {
        if(s == e) {v = val; return;}
        else if(x > m) r->update(x, val);
        else l->update(x, val);
        v = max(l->v, r->v);
    }
    int rmax(int x, int y) {
        if(x > y) return -1;
        if(x <= s && e <= y) return v;
        else if(x > m) return r->rmax(x, y);
        else if(y <= m) return l->rmax(x, y);
        else return max(l->rmax(x, y), r->rmax(x, y));
    }
} *root2;

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int n, q, x, y;
    cin >> n;
    int a[n], b[n];
    vector<int> dis;
    for(int i = 0; i < n; i++) {
        cin >> a[i];
        dis.push_back(a[i]);
    }
    sort(dis.begin(), dis.end());
    dis.erase(unique(dis.begin(), dis.end()), dis.end());
    for(int i = 0; i < n; i++) b[i] = lower_bound(dis.begin(), dis.end(), a[i])-dis.begin();
    vector<pair<int, int>> qry[n];
    cin >> q;
    int ans[q];
    for(int i = 0; i < q; i++) {
        cin >> x >> y;
        x--; y--;
        qry[y].push_back({x, i});
    }
    root = new node(0, n-1);
    root2 = new node2(0, n);
    for(int i = 0; i < n; i++) {
        int cur = root2->rmax(b[i], n);
        while(cur != -1) {
            root->update(cur, a[cur]-a[i]);
            if(a[cur] == a[i]) break;
            cur = root2->rmax(b[i], upper_bound(dis.begin(), dis.end(), (a[cur]+a[i])/2)-dis.begin()-1);
        }
        cur = root2->rmax(0, b[i]);
        while(cur != -1) {
            root->update(cur, a[i]-a[cur]);
            if(a[cur] == a[i]) break;
            cur = root2->rmax(lower_bound(dis.begin(), dis.end(), (a[cur]+a[i]+1)/2)-dis.begin(), b[i]);
        }
        for(auto [j, idx] : qry[i]) ans[idx] = root->rmin(j, i);
        root2->update(b[i], i);
    }
    for(int i = 0; i < q; i++) cout << ans[i] << '\n';
}
