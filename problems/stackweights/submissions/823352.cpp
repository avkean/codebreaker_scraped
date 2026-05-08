#include<bits/stdc++.h>
using namespace std;

/*
we can write every weight W[i] as (W[1] + delta[1] + delta[2] + ... + delta[i-1]),
so sum on left side is
W[1] * (# elements) + delta[1] * (# elements > 1) + delta[2] * (# elements > 2), etc.

so, we can count the coefficient for every delta sum
the sum on left side can be written as
W[1] * L[0] + delta[1] * L[1] + ...
similarly for right side:
W[1] * R[0] + delta[1] * R[1] + ...

so i think the only way for L >= R, is if L[0] >= R[0] AND L[1] >= R[1] AND... etc.
otherwise, we can always set one delta term super big to make the other side bigger.

now, the remaining is just to update this structure and query it efficiently.
naturally this is difference array w/ segtree. (specifics are intuitive, see below).
*/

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


int n; 
constexpr int SZ_INF = 1e9+100;

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
    cin>>n;
    node<int> diff(0, SZ_INF); // = left - right at some point
    for (int i = 1; i <= n; i++) {
        int c, s; cin >> c >> s;
        if (s==1) {
            // so, we have left c.
            // this means, for left, everything < c has +1
            // aka, diff +1 for 0..c-1
            diff.add(0, c-1, 1);
        } else {
            diff.add(0, c-1, -1);
        }

        // need to check 
        // if diff L-R >= 0 for all L,  AND >0 at some point then L
        int min = diff.range_min(0, SZ_INF), max = diff.range_max(0, SZ_INF);
        bool is_l = (min >= 0 && max > 0);
        bool is_r = (max <= 0 && min < 0);
        cout<<(is_l ? ">" : (is_r ? "<" : "?"))<<"\n";
    }
}