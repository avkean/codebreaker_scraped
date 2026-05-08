#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include <functional>
#include <iostream>
using namespace __gnu_pbds;
using namespace std;
#define for0(i, n) for(int i=0; i<n; i++)
#define for1(i, n) for(int i=1; i<=n; i++)
#define mnto(a, b) a = min(a, (__typeof__(a))b)
#define mxto(a, b) a = max(a, (__typeof__(a))b)
#define sz(a) (int)a.size();
#define ll long long
#define pii pair<int, int>
#define pll pair<ll, ll>
#define pil pair<int, ll>
#define pli pair<ll, int>
#define arint vector<int>
#define arll vector<ll>
#define arpii vector<pii>
#define arpll vector<pll>
#define arpil vector<pil>
#define arpli vector<pli>
#define arbool vector<bool>
#define archar vector<char>
#define matint vector<arint>
#define matll vector<arll>
#define matpii vector<arpii>
#define matpll vector<arpll>
#define matpil vector<arpil>
#define matpli vector<arpli>
#define f first
#define s second
#define all(x) x.begin(), x.end()
#define pb push_back
#define mp make_pair
#define FAST_IO cin.tie(0), ios_base::sync_with_stdio(0);
#define INF 1000000001
#define MAXN 10000067
#define LOG2N __lg(MAXN);
//~ #define int ll

//VARIABLES FOR DSA------------------------------------------
int n;

//CODED DS HERE
struct segtree{
	int h = sizeof(int) * 8 - __builtin_clz(n); //HEIGHT OF SEGTREE
    arpii t; //SEGTREE
	arpii d; //DELAYTREE
	
	//COMBINE FUNCTION--------------------------------------------------
	pii comupd(pii a, pii b){ //CHANGE
		return {max(a.f, b.f), min(a.s, b.s)};
	}
	
	pii comque(pii a, pii b){ //CHANGE
		return {max(a.f, b.f), min(a.s, b.s)};
	}
	
	//INITIALIZE--------------------------------------------------------
    void buildseg(arpii ar){
		t.resize(n*2); d.resize(n);
		for(int i=0; i<n; ++i) //0-INDEX VECTOR
			t[n+i] = ar[i];
        for(int i = n-1; i>0; i--) 
			t[i] = comque(t[i<<1], t[i<<1|1]); 
    }
	
	//NORMAL------------------------------------------------------------
    void update(int pos, pii val) { //POINT ASSIGNMENT
        for(t[pos+=n]=val; pos>>=1; ) 
			t[pos] = comupd(t[pos<<1], t[pos<<1|1]);
    }
	
    pii query(int l, int r){ //INTERVAL [l, r)
		pii resl = {0, INF}, resr = resl;
		for(l+=n, r+=n; l<r; l>>=1, r>>=1) {
			if(l&1) resl = comque(resl, t[l++]);
			if(r&1) resr = comque(resr, t[--r]);
		}
		return comque(resl, resr);
    }
    
    //LAZY--------------------------------------------------------------
    //~ void apply(int p, int val){
		//~ t[p] = comupd(t[p], val);
		//~ if(p<n) 
			//~ d[p] = comupd(d[p], val);
	//~ }

	//~ void build(int p){
		//~ while(p>1) 
			//~ p >>= 1, 
			//~ t[p] = comupd(comque(t[p<<1], t[p<<1|1]), d[p]);
	//~ }

	//~ void push(int p){
		//~ for(int s=h; s>0; --s){
			//~ int i = p >> s;
			//~ if(d[i] != 0){
				//~ apply(i<<1, d[i]);
				//~ apply(i<<1|1, d[i]);
				//~ d[i] = 0;
			//~ }
		//~ }
	//~ }

	//~ void upd(int l, int r, int val){
		//~ l += n, r += n;
		//~ int l0 = l, r0 = r;
		//~ for (; l < r; l >>= 1, r >>= 1){
			//~ if (l&1) apply(l++, val);
			//~ if (r&1) apply(--r, val);
		//~ }
		//~ build(l0);
		//~ build(r0 - 1);
	//~ }

	//~ int query(int l, int r){
		//~ l += n, r += n;
		//~ push(l);
		//~ push(r - 1);
		//~ int res = -2e9; //CHANGE
		//~ for(l+=n, r+=n; l<r; l>>=1, r>>=1) {
			//~ if(l&1) resl = comque(resl, t[l++]);
			//~ if(r&1) resr = comque(resr, t[--r]);
		//~ }
		//~ return comque(resl, resr);
	//~ }
};

struct tgraph{
	matint al;
	matint par;
		
	void read(){
		al.resize(n+5);
		for1(i, n-1){
			int u, v;
			cin>>u>>v;
			u++, v++;
			al[u].pb(v);
			al[v].pb(u);
		}
	}
	
	void dfs(){
		stack<pii> st;
		st.push({0, 1});
		while(!st.empty()){
			int p = st.top().f, node = st.top().s;
			st.pop();
			par[0][node] = p;
			for(int i:al[node]){
				if(i == p) continue;
				st.push({node, i});
			}
		}
	}
	
	void build2dec(){
		int h = __lg(n);
		par.resize(__lg(n) + 1, arint(MAXN, 0));
		dfs();
		for1(i, h){
			for1(j, n){
				par[i][j] = par[i-1][par[i-1][j]];
			}
		}	
	}
	
	int kpar(int node, int k){
		int h = __lg(n);
		for0(i, h+1){
			if(k>>i & 1){
				node = par[i][node];
			}
		}
		return node;
	}
};

struct dsunion{
	arint par, sz, rk;
	
	void resize(int l){
		par.resize(l);
		sz.resize(l);
		rk.resize(l);
	}
	
	void make(int v){
	    par[v] = v;
		//~ sz[v] = 1; //BY SIZE
		rk[v] = 0; //BY RANK
	}
	
	int find(int v){
	    if (v == par[v])
	        return v;
	    return par[v] = find(par[v]);
	}

	bool merge(int a, int b){
	    a = find(a);
	    b = find(b);
	    if (a != b){
			//BY SIZE
			//~ if(sz[a] < sz[b]) swap(a, b);
			//~ sz[a] += sz[b];
			//BY RANK
			if(rk[a] < rk[b]) swap(a, b);
			if(rk[a] == rk[b]) rk[a]++;
			par[b] = a;
			return true;
	    }
	    return false;
	}
};

typedef tree<int, null_type, less_equal<int>, rb_tree_tag,
             tree_order_statistics_node_update>
    ordered_multiset;

//CODED ALGO HERE--------------------------------------------

arint dijkstra(matpii al, int st){ //SINGLE SOURCE SHORTEST PATH (POSITIVE)
	arint d(MAXN, INF);
	priority_queue<pii, vector<pii>, greater<pii>> pq;
	pq.push({0, st});
	while(!pq.empty()){
		int weight = pq.top().f, node = pq.top().s;
		
		pq.pop();
		if(d[node] == -1)
			d[node] = weight;
		else
			if(d[node] < weight) continue;
		for(auto [v, w]:al[node]){
			if(d[v] > weight + w){
				d[v] = weight + w;
				pq.push({d[v], v});
			}
		}
	}
	return d; //DIST FROM ST TO OTHER NODES
}

pair<arint, bool> bellman_ford(matpii al, int st){ //SSSP (NEGATIVE), NEGATIVE WEIGHT LOOP
    //SSSP
    arint d(MAXN, INF);
    d[st] = 0;
    for1(i, n-1){
        bool modified = false;
        for1(v, n){
			if(d[v] == INF) continue;
			for(auto node:al[v]){
				if(d[v] + node.s > d[node.f]) continue;
				d[node.f] = d[v] + node.s;
				modified = true;
			}
		}
		
		if(!modified) break;
    }
    //CHECK FOR NEGATIVE LOOP
	bool isNegLoop = false;
    for1(i, n-1){
		if(isNegLoop == true) break;
		for1(v, n){
			if(isNegLoop == true) break;
			for(auto node:al[v]){
				if(d[v] + node.s >= d[node.f]) continue; 
				isNegLoop = true;
				break;
			}
		}
	}
    return {d, isNegLoop};
}

matint floyd_warshall(matpii al){ //ALL PAIRS SHORTEST PATH
	matint ans(n+5, arint(n+5, INF));
	for1(i, n){
		ans[i][i] = 0;
		for(auto [v, w]:al[i]){
			ans[i][v] = min(ans[i][v], w);
		}
	}	
	for1(m, n)
		for1(u, n)
			for1(v, n){
				if(ans[u][m] && ans[m][v])
					ans[u][v] = min(ans[u][v], ans[u][m] + ans[m][v]);
			}
	return ans;
}

matpii mst_kruskal(vector<pair<int, pii>> edges, int e){ //edges[i] = {weight, {u, v}}
	bool isV[n+5] = {0};
	matpii al(n+5, arpii());
	sort(edges.begin()+1, edges.begin()+1+e); //MIN SPANNING TREE
	for1(i, e){
		int w = edges[i].f, u = edges[i].s.f, v = edges[i].s.s;
		if(isV[u] && isV[v]) continue; //DIRECTED
		isV[u] = isV[v] = true;
		al[u].pb({v, w});
	}
	return al;
}

matpii mst_prim(matpii al){
	//PRIM
	bool isV[n+5] = {0};
	matpii ans(n+5, arpii());
	priority_queue<pair<int, pii>, vector<pair<int, pii>>, greater<pair<int, pii>>> pq; //MIN SPANNING TREE
	pq.push({0, {0, 1}}); //MIN SPANNING TREE
	while(!pq.empty()){
		int w = pq.top().f, u = pq.top().s.f, v = pq.top().s.s; 
		pq.pop();
		isV[u] = isV[v] = true;
		ans[u].pb({v, w}); //DIRECTED
		for(auto i:al[v]){
			if(isV[v] && isV[i.f]) continue;
			pq.push({i.s, {v, i.f}});
		}
	}
	return ans;
}

//VARIABL HERE----------------------------------------------
int s;
ll m;
arbool isV;
arint ar;

//CODE-------------------------------------------------------
void solve(){
	cin>>n>>m>>s;
	ar.resize(n+5);
	
	for1(i, n) cin>>ar[i];
	
	for1(i, n){
		if(ar[i] == -1) continue;
		if(ar[ar[i]] == -1) ar[ar[i]] = i;
		if(ar[ar[i]] != i){
			cout<<"NO\n";
			return;
		}
	}
	
	int cnt = 0;
	for1(i, n) if(ar[i] == -1) cnt++;
	//~ cerr<<"[cnt] = ["<<cnt<<"]\n";
	
	arll dp(cnt+5, 0);
	dp[0] = dp[1] = 1 % m;
	for(int i=2; i<=cnt; i++){
		dp[i] = (dp[i-1] + ((i-1)*dp[i-2] % m)) % m;
	}
	
	//~ cerr<<"[dp] = [";
	//~ for1(i, cnt) cerr<<dp[i]<<", ";
	//~ cerr<<"]\n";
	
	for1(i, n)
		if(ar[i] == -1)
			ar[i] = i;
	
	cout<<"YES\n";
	for1(i, n) cout<<ar[i]<<" ";
	cout<<"\n"<<dp[cnt]<<"\n";
}

int32_t main(){
    FAST_IO
	//~ freopen("INP.txt", "r", stdin);
	//~ freopen("OUT.txt", "w", stdout);
    solve();
    return 0;
}
