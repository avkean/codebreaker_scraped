#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define int long long
struct line {
	ll m, c;
    line(): m(0), c(-3e18) {}
    line(int _m, ll _c): m(_m), c(_c) {}
    ll operator()(int x) {return m*x+c;}
	bool operator==(line y) {return m==y.m&&c==y.c;}
};
struct node {
    int s, e, m; ll v; line sth;
    node *l, *r;
    node(int _s, int _e): s(_s), e(_e), m((0LL+s+e)/2), l(NULL), v(0) {}
    void create() {
        if(!l) {
            l = new node(s,m);
            r = new node(m,e);
        }
    }
    void up(int x, int y, line nl, node *&nw) {
		nw = new node(s,e);
		nw->l=l;nw->r=r;nw->sth=sth;
		nw->v = max({v,nl(x),nl(y-1)});
        if(s==x&&y==e) {
            bool lft = nl(s)>sth(s), mid = nl(m)>sth(m), rgt = nl(e)>sth(e);
            if(mid) swap(nl,nw->sth);
            if(e-s==1||nl==line()||lft==rgt) return;
            nw->create();
            if(lft!=mid) nw->l->up(x,m,nl,nw->l);
            else nw->r->up(m,y,nl,nw->r);
            return;
        }
        nw->create();
        if(x>=m) return nw->r->up(x,y,nl,nw->r);
        if(y<=m) return nw->l->up(x,y,nl,nw->l);
        nw->l->up(x,m,nl,nw->l); nw->r->up(m,y,nl,nw->r);
    }
    ll qry(int x, int y) {
		if(x==s&&y==e) return v;
		if(!l) return max(sth(x),sth(y-1));
		if(y<=m) return max({sth(x),sth(y-1),l->qry(x,y)});
		if(x>=m) return max({sth(x),sth(y-1),r->qry(x,y)});
		return max({sth(x),sth(y-1),l->qry(x,m),r->qry(m,y)});
    }
} *rt[50005];
signed main() {
	rt[0] = new node(1,1000000001);
	int n, q; cin >> n >> q;
	for(int v,l,r,a,b,last=0,cnt=0;q--;) {
		cin >> v;
		if(v==2) {
			cin >> v >> l >> r >> a >> b;
			l^=last; r^=last;
			assert(1<=l && l<=r && r<=n);
			rt[v]->up(l,r+1,line(a,b),rt[++cnt]);
		} else {
			cin >> v >> l >> r;
			l^=last; r^=last;
			assert(1<=l && l<=r && r<=n);
			last = max(0LL,rt[v]->qry(l,r+1));
			cout << last << "\n";
		}
	}
}