#include <bits/stdc++.h>
using namespace std;

//range add, range min seggs
#define int long long
struct node {
    int s,e;
    int m;
    node *l, *r;
    int val, lazy;
    node (int _s, int _e) {
        s = _s; e = _e;
        m = (s+e)/2;
        val = 0; lazy = 0;
        if (s!=e) l = new node(s,m), r=new node(m+1,e);
    }
    void upd(int x, int y, int v) {
        if (x<=s and y>=e) {val += v; lazy += v;return;}
        prop();
        if (y<=m) l->upd(x,y,v);
        else if (x >= m+1) r->upd(x,y,v);
        else l->upd(x,m,v), r->upd(m+1,y,v);
        val = min(l->val, r->val);
    }
    int qry(int x, int y) {
        if (x<=s and y>=e) {return val;}
        prop();
        if (y<=m) return l->qry(x,y);
        else if (x >= m+1) return r->qry(x,y);
        else return min(l->qry(x,m), r->qry(m+1,y));
    }
    void prop() {
        l->val += lazy;
        l->lazy += lazy;
        r->val += lazy;
        r->lazy += lazy;
        lazy = 0;
    }
}*root;


signed main() {
    int n,k; cin >> n >> k;
    int a[n]; for (int i = 0; i < n; i++) cin >> a[i];
    int b[n+1]; for (int i = 0; i < n; i++) cin >> b[i];
    k++;
    for (int i = 0; i < n; i++) a[i] = (b[i]-a[i]+k)%k;
    root = new node(0,n);
    for (int i = 0; i <= n; i++) {
        if (i==0) b[i] = a[i];
        else if (i==n) b[i] = (2*k-a[i-1])%k;
        else b[i] = (a[i]-a[i-1]+k)%k;
    }
    priority_queue<pair<int,int>> pq;
    int pref = 0;
    for (int i = 0; i <= n; i++) {
        pref += b[i];
        root->upd(i,i,pref);
    }
    int times = pref/k;
    //now you want to ensure all psums are >= 0
    for (int i = 0; i <= n; i++) pq.push({b[i],i});
    for (int i = 0; i <= n; i++) {
        auto cur = pq.top(); pq.pop();
        if (root->qry(cur.second,n) >= k) {
            root->upd(cur.second,n,-k);
            b[cur.second] -= k;
        }
    }
    int ans = 0;
    for (int i = 0; i <= n; i++) ans += abs(b[i]);
    cout << ans/2;
}