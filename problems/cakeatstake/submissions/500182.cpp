#include <bits/stdc++.h>
using namespace std;
#define fi first
#define se second
#define mp make_pair
#define pb push_back
#define LL_MAX LONG_LONG_MAX
#define LL_MIN LONG_LONG_MIN
#define speed ios_base::sync_with_stdio(false); cin.tie(0)
#define stMx(a,b) a = max(a,b)
#define stMn(a,b) a = min(a,b)
typedef pair<int,int> ii;
typedef vector<int> vi;
typedef set<int> si;
typedef vector<ii> vii;
typedef set<ii> sii;
#define REP(i, a, b) for(int i = a; i < b; i++)
#define HASTC 0
mt19937 rng(69);
struct node{
    int v, pri, sz;
    node *l, *r;
    node(int x): v(x), pri(rng()), sz(1), l(nullptr), r(nullptr) {}
};
node *treap[2];
int sz(node *treap) {return treap?treap->sz:0;}
// merge two treaps lft and rgt and store result in par
void merge(node *&par, node *lft, node *rgt) {
    if(!lft) {par=rgt; return;}
    if(!rgt) {par=lft; return;}
    if(lft->pri>rgt->pri) {merge(lft->r, lft->r, rgt); par=lft;}
    else {merge(rgt->l, lft, rgt->l); par=rgt;}
    par->sz=1+sz(par->l)+sz(par->r);
}
// split par into two treaps lft and rgt s.t. all idx in lft <= x, all idx in r > x (1-idx)
void split(node *par, node *&lft, node *&rgt, int x) {
    if(!par) return void(lft=rgt=nullptr);
    if(sz(par->l)<x) { // par is in left half
        split(par->r, par->r, rgt, x-sz(par->l)-1);
        lft=par;
    } else { // par is in right half
        split(par->l, lft, par->l, x);
        rgt=par;
    }
    par->sz=1+sz(par->l)+sz(par->r);
}
void swapcake(int l, int r) {
    node *T1, *T2, *T3, *T4, *T5, *T6;
    split(treap[0],T2,T3,r/2);
    split(T2,T1,T2,(l-1)/2);
    split(treap[1],T5,T6,(r+1)/2);
    split(T5,T4,T5,l/2);
    merge(treap[0],T1,T5);
    merge(treap[0],treap[0],T3);
    merge(treap[1],T4,T2);
    merge(treap[1],treap[1],T6);
}
int perm[121010];
void add(node *treap, int addv) {
    if(!treap) return;
    perm[2*sz(treap->l)+addv]=treap->v;
    treap->v = 2*sz(treap->l)+addv;
    add(treap->l, addv);
    add(treap->r, addv+2*sz(treap->l)+2);
}
main() {
	ios_base::sync_with_stdio(0); cin.tie(0);
    int n, c, m, a, l, r; long long k; cin >> n >> c >> m >> k;
    ii op[m]; bool cake[n+1]; fill(cake,cake+n+1,0);
    REP(i,0,c) {int a; cin >> a; cake[a] = 1;}
    treap[0]=new node(2); treap[1]=new node(1);
    REP(i,3,n+1) merge(treap[i&1],treap[i&1],new node(i));
    REP(hello,0,m) cin>>op[hello].fi>>op[hello].se;
    REP(hello,0,m) {
        l=op[hello].fi,r=op[hello].se;
        if(l<r) swapcake(l,r);
        else if(r&1) {
            if(l<n) swapcake(l,n-1);
            if(r>1) swapcake(2,r);
            node *t1, *tn;
            split(treap[n&1], treap[n&1], tn, (n-1)>>1);
            split(treap[1], t1, treap[1], 1);
            merge(treap[1], tn, treap[1]);
            merge(treap[n&1], treap[n&1], t1);
        } else {
            swapcake(l,n);
            swapcake(1,r);
        }
    }
    add(treap[0],2);
    add(treap[1],1);
    bool vis[n+1]; fill(vis,vis+n+1,0);
    vi permNw(n+1);
    for(int i=1;i<=n;i++) if(!vis[i]) {
        vector<int> v;
        for(int j=i;(j=perm[j])!=i;) {
            vis[j]=1;
            v.push_back(j);
        }
        v.push_back(i);
        for(int i=0;i<v.size();i++) permNw[v[i]]=v[(i+(k/m))%v.size()];
    }
    REP(hello,0,k%m) {
        l=op[hello].fi,r=op[hello].se;
        if(l<r) swapcake(l,r);
        else if(r&1) {
            if(l<n) swapcake(l,n-1);
            if(r>1) swapcake(2,r);
            node *t1, *tn;
            split(treap[n&1], treap[n&1], tn, (n-1)>>1);
            split(treap[1], t1, treap[1], 1);
            merge(treap[1], tn, treap[1]);
            merge(treap[n&1], treap[n&1], t1);
        } else {
            swapcake(l,n);
            swapcake(1,r);
        }
    }
    add(treap[0],2);
    add(treap[1],1);
    REP(i,1,n+1) if(cake[permNw[perm[i]]]) cout << i << " ";
}