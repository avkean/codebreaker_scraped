#include<bits/stdc++.h>
using namespace std;

#define int long long

// Usage: node<T>* st = new node<T>(0, n-1, arr);
// Methods: add(x,y,v), set(x,y,v), range_sum(x,y), range_min(x,y), range_max(x,y).

template <class T>
struct node {
    int s,e; T mn,mx,sum; bool hset; T addv,setv; node *l,*r;
    node(int ss,int ee,T a[] = nullptr): s(ss),e(ee),mn(T()),mx(T()),sum(T()),hset(false),addv(T()),setv(T()),l(nullptr),r(nullptr) {
        if (!a) return;
        if (s==e) { mn = mx = sum = a[s]; }
        else {
            int m=(s+e)>>1;
            l=new node<T>(s,m,a);
            r=new node<T>(m+1,e,a);
            pull();
        }
    }
    void make_child() {
        if (s==e || l) return;
        int m=(s+e)>>1;
        l=new node<T>(s,m);
        r=new node<T>(m+1,e);
    }
    void apply_set(T v) {
        hset=true; setv=v; addv=T(); mn=mx=v; sum=v*T(e-s+1);
    }
    void apply_add(T v) {
        if (hset) { apply_set(setv+v); return; }
        addv+=v; mn+=v; mx+=v; sum+=v*T(e-s+1);
    }
    void push() {
        if (s==e || !l) return;
        if (hset) { l->apply_set(setv); r->apply_set(setv); hset=false; setv=T(); }
        if (addv!=T()) { l->apply_add(addv); r->apply_add(addv); addv=T(); }
    }
    void pull() {
        if (!l) return;
        sum = l->sum + r->sum;
        mn = std::min(l->mn,r->mn);
        mx = std::max(l->mx,r->mx);
    }
    void add(int x,int y,T v) {
        if (x>e || y<s) return;
        if (x<=s && e<=y) { apply_add(v); return; }
        make_child(); push();
        l->add(x,y,v); r->add(x,y,v); pull();
    }
    void set(int x,int y,T v) {
        if (x>e || y<s) return;
        if (x<=s && e<=y) { apply_set(v); return; }
        make_child(); push();
        l->set(x,y,v); r->set(x,y,v); pull();
    }
    T range_sum(int x,int y) {
        if (x>e || y<s) return T();
        if (x<=s && e<=y) return sum;
        if (!l || hset) return sum*T(std::min(e,y)-std::max(s,x)+1)/T(e-s+1);
        push();
        return l->range_sum(x,y) + r->range_sum(x,y);
    }
    T range_min(int x,int y) {
        if (x>e || y<s) return std::numeric_limits<T>::max();
        if (x<=s && e<=y) return mn;
        if (!l || hset) return mn;
        push();
        return std::min(l->range_min(x,y),r->range_min(x,y));
    }
    T range_max(int x,int y) {
        if (x>e || y<s) return std::numeric_limits<T>::min();
        if (x<=s && e<=y) return mx;
        if (!l || hset) return mx;
        push();
        return std::max(l->range_max(x,y),r->range_max(x,y));
    }
    // To get first >= (or >), use mx instead and change mn>v test to mx<v (or <=v).
    int first_le(int x, int y, int v) { // first in [x,y] <= v
        if (y < s || e < x) return -1; if (mn > v) return -1;
        if (s == e) return s;
        make_child(); push();
        int res = l->first_le(x,y,v); if (res != -1) return res;
        return r->first_le(x,y,v);
    }
    ~node(){ delete l; delete r; }
};

struct Cand {
    int s,e,h;
};

signed main() {
    int n,m;cin>>n>>m;
    vector<int> Cost(n);for(int i = 0; i < n; i++) cin>>Cost[i];
    vector<Cand> v; for (int i = 0; i < m; i++) {
        int s,e,h; cin>>s>>e>>h;
        v.push_back({s,e,h});
    }
    sort(v.begin(), v.end(), [](Cand a, Cand b) {
        return a.e != b.e ? (a.e < b.e) : (a.s < b.s);
    });

    node<int> Value(0, n); // Value(l) = dp(l-1) + revenue (l..r) - cost (l..r), as r sweeps
    vector<int> dp(n, 0);

    auto v_ptr = v.begin();

    for (int r = 0; r < n; r++) {
        /// update for r
        // revenue term
        {
            while (v_ptr != v.end() && v_ptr->e <= r) {
                Value.add(0, v_ptr->s, v_ptr->h);
                v_ptr++;
            }
        }
        // cost term
        Value.add(0, r, -Cost[r]);

        /// get this dp
        int bestValue = Value.range_max(0, r);
        dp[r] = max((r==0?0:dp[r-1]), bestValue);

        /// update dp term
        // because Value(l) = dp(l-1)+..., once we find dp(r), we should update Value(r+1)
        Value.add(r+1, r+1, dp[r]);
    }

    cout<<dp[n-1]<<endl;
}