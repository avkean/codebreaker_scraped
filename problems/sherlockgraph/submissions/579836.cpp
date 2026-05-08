#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define REP(i, a, b) for(int i = a; i < b; i++)
#define all(v) begin(v), end(v)
const int MAXN = 1e5 + 5;
const int MAXH = 17;

int cnt, cnt2;
vector<pair<int,int>> adj[MAXN];
int component[MAXN], pre[MAXN];
vector<int> st;
int dfs(int x, int p) {
	int cur = pre[x] = ++cnt, fst = cur, bg = st.size();
	st.push_back(x);
	for(auto [y, e]: adj[x]) if(e != p) {
		if(pre[y])
			fst = min(fst, pre[y]);
		else
			fst = min(fst, dfs(y,e));
	}
	if(fst == cur) {
		for(int i=bg;i<st.size();i++) component[st[i]] = cnt2;
		cnt2++;
		st.resize(bg);
	}
	return fst;
}

vector<int> adj_bridge[MAXN];
int j[MAXN], h[MAXN], p[MAXN];
void dfs_norm(int x, int par) {
	p[x] = par;
	for(auto i: adj_bridge[x]) if(i != par) {
		h[i] = h[x] + 1;
		j[i] = (h[x]+h[j[j[x]]]==h[j[x]]*2?j[j[x]]:x);
		dfs_norm(i, x);
	}
}
int lca(int a, int b) {
	if(h[a]>h[b]) swap(a,b);
	while(h[b]>h[a]) b=(h[j[b]]<h[a]?p[b]:j[b]);
	while(a!=b) {
		if(j[a]==j[b]) a=p[a],b=p[b];
		else a=j[a],b=j[b];
	}
	return a;
}

int main() {
	int N, E, Q, A, B, C, D; cin >> N >> E >> Q;
	REP(i,0,E) {
		cin>>A>>B;
		adj[A].pb({B,i});
		adj[B].pb({A,i});
	}
	dfs(1,-1);
	REP(i,1,N+1)
		for(auto [j, e]: adj[i])
			if(component[i]!=component[j])
				adj_bridge[component[i]].pb(component[j]);
	dfs_norm(0, -1);
	REP(i,0,Q) {
		cin >> A >> B >> C >> D;
		A = component[A]; B = component[B]; C = component[C]; D = component[D];
		int lcd = lca(C,D);
		if(lca(A,lcd)!=lcd) A = lcd;
		if(lca(B,lcd)!=lcd) B = lcd;
		if(h[lca(A,C)]>h[lcd]&&h[lca(B,C)]>h[lcd]) cout << h[C]+h[D]-2*h[lcd]-abs(h[lca(A,C)]-h[lca(B,C)])<<"\n";
		else if(h[lca(A,D)]>h[lcd]&&h[lca(B,D)]>h[lcd]) cout << h[C]+h[D]-2*h[lcd]-abs(h[lca(A,D)]-h[lca(B,D)])<<"\n";
		else {
			if(h[lca(B,C)]>h[lcd]) swap(A,B);
			if(h[lca(A,D)]>h[lcd]) swap(A,B);
			cout << h[C]+h[D]-h[lca(A,C)]-h[lca(B,D)]<<"\n";
		}
	}
}