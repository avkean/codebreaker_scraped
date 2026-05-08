#include<bits/stdc++.h>
using namespace std;

using ld = long double;

#define int long long
#define pii pair<int,int>
#define forn(i,j) for(int i = 0; i < j; ++i)
#define forrange(i,j,k) for(int i = j; i < k; ++i)
#define vi vector<int>
#define vpii vector<pii>
#define f first
#define s second
#define pb push_back
#define all(x) x.begin(),x.end()

const int MOD = 1e9+7; const int INF = 1e17+1; const int maxN = 2e5+1;

void setIO(string name){
	ios_base::sync_with_stdio(0);
	cin.tie(0);

	if(!name.empty()){
		freopen((name + ".in").c_str(),"r",stdin);
		freopen((name + ".out").c_str(),"w",stdout);
	}
}

vpii graph[maxN]; vi edges;
int dp[maxN],marked[maxN],tin[maxN],tout[maxN], j = 0; 
pii par[maxN];

void dfs_init(int src, int prev){
	tin[src] = ++j;
	for(auto [ch,e] : graph[src]){
		if(ch == prev) continue;

		par[ch] = {src,e};
		dfs_init(ch,src);
	}

	tout[src] = j;
} 

void dfs(int src, int prev){
	vi curr;
	for(auto [ch,e] : graph[src]){
		if(ch == prev) continue;
		if(marked[e]) continue;

		dfs(ch,src);
		curr.pb(dp[ch]);
	}

	sort(all(curr),greater<int>()); int ptr = 1;

	if(!curr.empty()){
		for(int j : curr){
			dp[src] = max(dp[src],j+ptr); ptr++;
		}		
	}
}

bool parent(int a, int b){
	return (tin[a] <= tin[b] && tout[a] >= tout[b]);
}

int search(int root1, int root2, int edge, int n){
	marked[edge]++;
	forrange(i,1,n+1) dp[i] = 0;

	dfs(root1,-1),dfs(root2,-1);
	marked[edge]--;

	return max(dp[root1],dp[root2]);
}

signed main(){
	setIO("");
	int n,k; cin >> n >> k;

	int root1,root2;

	cin >> root1;
	if(k > 1) cin >> root2;

	forn(i,n-1){
		int a,b; cin >> a >> b;
		graph[a].pb({b,i}); graph[b].pb({a,i});
	}

	dfs_init(1,-1);

	if(k == 1 || (root1 == root2)){
		dfs(root1,-1);
		cout << dp[root1] << endl;
		return 0;
	}

	int pr1 = root1, pr2 = root2; 

	while(!parent(pr1,pr2)){
		edges.pb(par[pr1].s);
		pr1 = par[pr1].f;
	}

	vi rt2;

	while(pr2 != pr1){
		rt2.pb(par[pr2].s);
		pr2 = par[pr2].f;
	}

	reverse(all(rt2));

	for(int j : rt2){
		edges.pb(j);
	}

	int lo = 0, hi = edges.size()-1;
	int res = INF;
	while(lo <= hi){
		int mid = (lo+hi)/2;
		int m1 = search(root1,root2,edges[mid-1],n);
		int m2 = search(root1,root2,edges[mid],n);

		res = min({res,m1,m2});

		if(m2 >= m1){
			hi = mid-1;
		}

		else{
			lo = mid+1;
		}
	}

	cout << res << endl;
}