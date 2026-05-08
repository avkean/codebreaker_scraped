#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int MAXN = 121010;
const int MAXH = 18;
struct line {
	int m; ll c;
	line(): m(0), c(-1e18) {}
	line(int _m, ll _c): m(_m), c(_c) {}
	ll operator()(int x) {return 1LL*m*x+c;}
	bool operator==(line y) {return m==y.m&&c==y.c;}
};
struct lcst {
	lcst *l, *r;
	int s, e, m;
	line sth;
	lcst(): s(0), e(1<<30), m(1<<29), l(NULL), r(NULL) {}
	lcst(int _s, int _e): s(_s), e(_e), m(0LL+_s+_e>>1), l(NULL), r(NULL) {}
	void create() {
		if(!l && e-s!=1) {
			l = new lcst(s,m);
			r = new lcst(m,e);
		}
	}
	void up(int x, line nl) {
		assert(x>=s);
		assert(x<e);
		if(s==x) {
			bool lft = nl(s)>sth(s), mid = nl(m)>sth(m), rgt = nl(e)>sth(e);
			if(mid) swap(nl,sth);
			if(e-s==1||lft==rgt||nl==line()) return;
			create();
			if(lft!=mid) l->up(s,nl);
			else r->up(m,nl);
			return;
		}
		create();
		if(x>=m) r->up(x,nl);
		else l->up(x,nl), r->up(m,nl);
	}
	ll qry(int x) {
		assert(x>=s);
		assert(x<e);
		if(!l||e-s==1) return sth(x);
		if(x<m) return max(l->qry(x),sth(x));
		return max(r->qry(x),sth(x));
	}
};
lcst sth[MAXN];
// process all edges
// take centroid?
int sub[MAXN];
int centP[MAXN];
int centH[MAXN];
vector<pair<int,int>> adj[MAXN];
int dfs0(int x, int p) {
	sub[x]=1;
	for(auto [i,di]: adj[x]) if(i!=p&¢P[i]==-2) sub[x]+=dfs0(i,x);
	return sub[x];
}
int dfs1(int x, int p, int n) {
	for(auto [i,di]: adj[x]) if(i!=p&¢P[i]==-2&&2*sub[i]>n) return dfs1(i,x,n);
	return x;
}
int he[MAXH][MAXN];
ll dist[MAXH][MAXN];
void dfs2(int x, int p, int cent, int l, int h, ll d) {
	he[l][x]=h; dist[l][x]=d;
	for(auto [i,di]: adj[x]) if(i!=p&¢P[i]==-2) {
		(sth[cent]).up(h,line(di,d-1LL*h*di));
		dfs2(i,x,cent,l,h+1,d+di);
	}
}
void dfs3(int x, int p, int l) {
	int cent = dfs1(x,p,dfs0(x,p));
	centP[cent] = p;
	centH[cent] = l;
	dfs2(cent,-1,cent,l,0,0);
	for(auto [i,di]: adj[cent]) if(centP[i]==-2) dfs3(i,cent,l+1);
}
main() {
	int n; cin >> n;
	fill(centP,centP+n+1,-2);
	for(int a,b,c,i=n;--i;) {
		cin >> a >> b >> c;
		adj[a].push_back({b,c});
		adj[b].push_back({a,c});
	}
	dfs3(1,-1,0);
	int m; cin >> m;
	for(int v,l;m--;) {
		cin >> v >> l;
		ll ans = 0;
		for(int c=v;~c;c=centP[c]) if(he[centH[c]][v]<=l) ans = max(ans,(sth[c]).qry(l-he[centH[c]][v])+dist[centH[c]][v]);
		cout << ans << "\n";
	}
}