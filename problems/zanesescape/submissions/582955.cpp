#include <bits/stdc++.h>
using namespace std;

#define int long long
#define pii pair<int, int>
#define mp make_pair
#define pb push_back
#define fi first
#define se second

struct line{
	int m, c;
	line (): m(0), c(LLONG_MAX){}//for min change LLONG_MIN to LLONG_MAX
	line (int m, int c): m(m), c(c){}
	int operator()(int x){return m*x+c;}
	bool operator==(line y){return m==y.m&&c==y.c;}
};

struct ooga{
	int s, e, m;
	line sth;
	ooga *l, *r;
	ooga(int s, int e): s(s), e(e), m((s+e)/2), l(nullptr), r(nullptr){}
	void create(){
		if (l!=nullptr)return;
		l = new ooga(s, m);
		r = new ooga(m, e);
	}
	void up(line nl){
		bool left = nl(s)<sth(s), mid = nl(m)<sth(m), right = nl(e)<sth(e);//for min change all > to <
		if (mid)swap(sth, nl);
		if (e-s==1 || nl==line() || left==right)return;
		create();
		if (left!=mid)l->up(nl);
		else r->up(nl);
	}
	int query(int x){
		if (e-s==1)return sth(x);
		if (l==nullptr)return sth(x);
		if (x<m)return min(sth(x), l->query(x));//for min change max to min
		else return min(sth(x), r->query(x));//for min change max to min
	}
}*lct[100005];

int n;
vector<vector<pii> > graph;
vector<vector<int> > twok;
vector<int> depth, dist, lvl, par, sz;

void dfs(int node, int p, int dep, int d){
	depth[node]=dep;
	dist[node]=d;
	twok[node][0]=p;
	for (int i=1; i<20; ++i)twok[node][i]=twok[twok[node][i-1]][i-1];
	for (auto num:graph[node])if (num.fi!=p)dfs(num.fi, node, dep+1, d+num.se);
}

int kth(int a, int k){
	for (int i=0; i<20; ++i)if (k&(1<<i))a=twok[a][i];
	return a;
}

int lca(int a, int b){
	if (depth[a]<depth[b])swap(a, b);
	a=kth(a, depth[a]-depth[b]);
	if (a==b)return a;
	for (int i=19; i>=0; --i)if (twok[a][i]!=twok[b][i])a=twok[a][i], b=twok[b][i];
	return twok[a][0];
}

int calc(int a, int b){
	return dist[a]+dist[b]-2*dist[lca(a, b)];
}

int dfs_size(int node, int p){
	sz[node]=1;
	for (auto num:graph[node])if (num.fi!=p&&lvl[num.fi]==-1)sz[node]+=dfs_size(num.fi, node);
	return sz[node];
}

int centroidfind(int node, int p, int size){
	for (auto num:graph[node])if (num.fi!=p&&lvl[num.fi]==-1&&sz[num.fi]>size/2)return centroidfind(num.fi, node, size);
	return node;
}

void build(int node, int p, int d){
	int c=centroidfind(node, p, dfs_size(node, p));
	par[c]=p;
	lvl[c]=d;
	lct[c]=new ooga(0, 1e12);
	for (auto num:graph[c])if (lvl[num.fi]==-1)build(num.fi, c, d+1);
}

void cupdate(int a, int b, int node){
	for (int c=node; c!=-1; c=par[c])lct[c]->up(line(b, a+calc(node, c)*b));
}

int cquery(int node){
	int res=LLONG_MAX/2;
	for (int c=node; c!=-1; c=par[c])res=min(res, lct[c]->query(calc(node, c)));
	return res;
}

vector<int> travel(vector<int> a, vector<signed> b, vector<signed> u, vector<signed> v, vector<signed> w){
	n=a.size();
	graph.resize(n);
	twok.resize(n, vector<int>(20));
	depth.resize(n);
	dist.resize(n);
	par.resize(n);
	sz.resize(n);
	lvl.resize(n, -1);
	for (int i=0; i<n-1; ++i){
		graph[u[i]].pb(mp(v[i], w[i]));
		graph[v[i]].pb(mp(u[i], w[i]));
	}
	dfs(0, 0, 0, 0);
	build(0, -1, 0);
	vector<pii> ord;
	for (int i=1; i<n; ++i)ord.pb(mp(b[i], i));
	sort(ord.begin(), ord.end(), greater<pii>());
	cupdate(a[0], b[0], 0);
	for (auto c:ord)cupdate(a[c.se]+cquery(c.se), b[c.se], c.se);
	vector<int> ans;
	for (int i=1; i<n; ++i)ans.pb(cquery(i));
	return ans;
}