#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF 1000000000000000000

struct node {
    int s, e, m;
    pair<int, int> v;
    node *l, *r;
    node(int _s, int _e) {
        s = _s, e = _e, m = (s+e)/2, v = {INF, s};
        if(s != e) {
            l = new node(s, m);
            r = new node(m+1, e);
        }
    }
    void update(int x, int val) {
        if(s == e) {v = {val, s}; return;}
        else if(x > m) r->update(x, val);
        else l->update(x, val);
        v = min(l->v, r->v);
    }
    pair<int, int> rmin(int x, int y) {
        if(x <= s && e <= y) return v;
        else if(x > m) return r->rmin(x, y);
        else if(y <= m) return l->rmin(x, y);
        else return min(l->rmin(x, y), r->rmin(x, y));
    }
} *even, *odd;

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int n;
    cin >> n;
    int a[n];
    odd = new node(0, n-1);
    even = new node(0, n-1);
    for(int i = 0; i < n; i++) {
        cin >> a[i];
        if(i % 2 == 0) even->update(i, a[i]);
        else odd->update(i, a[i]);
    }
    priority_queue<tuple<int, int, int, int, int, int>> pq;
    pair<int, int> t1 = even->rmin(0, n-1);
    pair<int, int> t2 = odd->rmin(t1.second, n-1);
    pq.push({-t1.first, -t2.first, 0, n-1, t1.second, t2.second});
    while(pq.size()) {
        auto[v1, v2, s, e, x, y] = pq.top();
        pq.pop();
        cout << -v1 << " " << -v2 << " ";
        if(s < x) {
            if(s % 2 == 0) {
                t1 = even->rmin(s, x-1);
                t2 = odd->rmin(t1.second, x-1);
            } else {
                t1 = odd->rmin(s, x-1);
                t2 = even->rmin(t1.second, x-1);
            }
            pq.push({-t1.first, -t2.first, s, x-1, t1.second, t2.second});
        }
        if(x+1 < y-1) {
            if((x+1) % 2 == 0) {
                t1 = even->rmin(x+1, y-1);
                t2 = odd->rmin(t1.second, y-1);
            } else {
                t1 = odd->rmin(x+1, y-1);
                t2 = even->rmin(t1.second, y-1);
            }
            pq.push({-t1.first, -t2.first, x+1, y-1, t1.second, t2.second});
        }
        if(y < e) {
            if((y+1) % 2 == 0) {
                t1 = even->rmin(y+1, e);
                t2 = odd->rmin(t1.second, e);
            } else {
                t1 = odd->rmin(y+1, e);
                t2 = even->rmin(t1.second, e);
            }
            pq.push({-t1.first, -t2.first, y+1, e, t1.second, t2.second});
        }
    }
}
