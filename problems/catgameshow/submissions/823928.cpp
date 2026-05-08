#include <bits/stdc++.h>
using namespace std;
#define int long long
#define REP(i, n) for (int i = 0; i < n; i++)
#define REP0(i, x, n) for (int i = x; i < n; i++)
#define pi pair<int, int>
#define mp make_pair
#define fi first
#define se second
#define ipii pair<int, pair<int, int>> 

int N,Q,B,K; //B of the N are black, and K times for the camera
char arr[500'020];
int a,b,c, ans = 0;

struct node{
    int s,e,m,v,lazy; //lazy is a boolean
    node *l, *r;
    void value() {v = l->v + r->v;}
    node(int S, int E) {
        s = S; e = E; m = (s + e) / 2;
        v = (e-s+1); lazy = 0;
        l = r = nullptr; //dont create children
    }
    void push() {
        if(s == e) return;
        if(!l && !r) { l = new node(s,m); r = new node(m+1,e);}
        if(lazy) {
            l->apply();
            r->apply(); lazy = 0;
        }
    }
    void apply() {
        v = (e-s+1) - v; //total - standing = sitting
        lazy = !lazy;
    }
    void upd(int a, int b) {
        if(a <= s && e <= b) {apply(); return;}
        push();
        if(a <= m) l->upd(a,b);
        if(b > m) r->upd(a,b);
        value();
    }
    int query() {
        if(s == e) return s;
        push();
        if(r && r->v > 0) return r->query();
        return l->query(); //if more are standing on the left than the right
    }
}*rt;

void solve() {
    cin>>N>>Q>>B>>K;
    REP(i,K) cin >> arr[i];
    rt = new node(0, N-1);
    vector<pi> black(N+1);
    REP(i,N) {black[i].fi = 0; black[i].se = 0;}
    int pc = 0;
    while(Q--) {
        cin >> a;
        if(a == 2) {
            cin >> b >> c;
            rt->upd(b,c);
        }
        else if(a == 1) {
            int ind = rt->query();
            if(arr[pc] == 'B') black[ind].fi++;
            else black[ind].se++;
            pc++;
        }
    }
    priority_queue<ipii> pq;
    REP(i, N) {
        pq.push(mp(black[i].fi - black[i].se, mp(black[i].fi, black[i].se)));
    }
    // sort(black.begin(), black.end());
    REP(i, N) {
        if(i < B) {
            ans += pq.top().se.fi; pq.pop();
        }
        else {
            ans += pq.top().se.se; pq.pop();
        }
    }
    cout<<ans<<"\n";
}

int32_t main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    solve();
    return 0;
}