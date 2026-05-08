#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pll pair<int, int>
#define mp make_pair
#define pb push_back
#define f first
#define s second
#define all(x) x.begin(), x.end()
#define sz(x) (int)x.size()
#define endl '\n'

signed main(){
	int n;cin>>n;
	vector<vector<int>> al(n+1);
	vector<int> v(n+1, 0), disc;
	for(int i=1;i<=n;i++){
		cin>>v[i];
		disc.pb(v[i]);
	}
	sort(all(disc));
	disc.erase(unique(all(disc)),disc.end());
	for(int i=0;i<n-1;i++){
		int a,b;cin>>a>>b;
		al[a].pb(b);
		al[b].pb(a);
	}
	for(int i=1;i<=n;i++){
		v[i]=lower_bound(all(disc), v[i])-disc.begin();
	}
	int t=0;
	vector<int> in(n+1, 0), out(n+1, 0);
	vector<vector<int>> occ(n+1); 
	auto dfs=[&](auto && dfs, int x, int p)->void{
		in[x]=++t;
		occ[v[x]].pb(in[x]);
		for(auto it: al[x]){
			if(it==p)continue;
			dfs(dfs, it, x);
		}
		out[x]=t;
		//printf("node %lld, colour %lld is in %lld out %lld\n", x, v[x], in[x], out[x]);
	};
	dfs(dfs, 1, 0);
	vector<pll> dir;
	vector<vector<int>> dal(n+1);
	auto dfs2=[&](auto && dfs2, int x, int p)-> void{
		if (occ[v[x]][0] < in[x] or occ[v[x]].back() > out[x]){
			
			dir.pb({x, p});
			dal[x].pb(p);
		}
		for(auto it: al[x]){
			if(it==p)continue;
			dfs2(dfs2, it, x);
			auto itr = lower_bound(all(occ[v[x]]), in[it]);
			if (itr != occ[v[x]].end() and *itr <= out[it]){
				dir.pb({x, it});
				dal[x].pb(it);
			}
		}
	};
	dfs2(dfs2, 1, 0);
	vector<bool> del(n+1, 0);
	bool ok=true;
	auto dfs3=[&](auto && dfs3, int x, int p) -> void{
		del[x]=true;
		for(auto it:dal[x]){
			//printf("at %lld, found dir edge to %lld, p is %lld\n", x, it, p);
			if(it != p){
				ok = false;
				return;
			}
		}
		for(auto it : al[x]){
			if(it != p) dfs3(dfs3, it, x);
		}
	};
	for(auto [a, b]: dir){
		// must be pointing away from b. 
		//printf("edge from %lld to %lld\n", a,b );
		if (!del[a]) dfs3(dfs3, a, b);
		if (!ok){
			cout<<0;
			return 0;
		}
	}
	int sum=0;
	for(int i=1;i<=n;i++){
		sum+=!del[i];
	}
	cout<<sum;
}
