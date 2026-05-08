#include <bits/stdc++.h>
using namespace std;
const int inf =  1e9;
#define ll long long
const int maxn = 200005;

#define DEBUG // comment before submission
#ifdef DEBUG
#define show(x) cout<<#x<<": "<<x<<"\n";
#define show2(x,y) cout<<#x<<": "<<x<<". "<<#y<<": "<<y<<"\n";
#define show3(x,y,z) cout<<#x<<": "<<x<<". "<<#y<<": "<<y<<". "<<#z<<": "<<z<<"\n";
#define showarr(x) cout<<#x<<": "; for(auto &i:x)cout<<i<<" ";cout<<"\n";
#define ps1(max, var, value) for(int i =0 ;i < max;i++){var[i]= value;}
#define ps2(max,max2, var, value) for(int i =0 ;i < max;i++){for(int j =0;j < max2;j++){var[i][j]=value;}}
#else
#define show(x)
#define show2(x,y)
#define show3(x,y,z)
#define showarr(x) 
#define ps1(max, var, value) 
#define ps2(max,max2, var, value) 


#endif
ll depth[maxn];
ll twok[maxn][20];
vector<ll> adj[maxn];
ll pval[maxn];


void dfs(ll node,ll parent){
	for(int i = 0 ; i < 19; i++){
		twok[node][i + 1] = twok[twok[node][i]][i];
	}
	
	
	for(auto child: adj[node]){
		if (child == parent) continue;
		depth[child] = depth[node] + 1;
		
		twok[child][0] = node;
		dfs(child, node);
	}
}

ll kthpar(ll a, ll k){
	for(int i =0;i < 20;i++){
		if(a == -1) break;
		if(k & (1 << i)) a= twok[a][i];
	}
	return a;
}

ll lca(ll a, ll b){
	if(depth[a] < depth[b]){//a > b
		swap(a,b);
	}
	a = kthpar(a, depth[a] - depth[b]);
	//cout << a << " " << b << endl;
	if( b== a){
		return b;
	}
	for(int k = 19; k >=0; k--){
		if(twok[a][k] != twok[b][k]){
			a = twok[a][k]; b= twok[b][k];
		}
	}
	return twok[a][0];
}

ll par[maxn];

ll findpar(ll x){
	if(par[x]==x) return x;
	return par[x] = findpar(par[x]);
}
void merge(ll x, ll y) {
    ll rep_x = findpar(x), rep_y = findpar(y);
    ll rep = (pval[rep_x] > pval[rep_y]) ? rep_x : rep_y;
    par[rep_x] = rep;
    par[rep_y] = rep;
}



int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	
	ll n;
	cin >> n;
	
	
	vector<pair<ll,ll>> val(n); //val, pos
	ll out[n];
	//vector<int> adj[n];
	//int parent[n];
	ll maxdist[n];
	twok[0][0] = 0;
	
	for(int i = 0; i < n; i++){
		par[i] = i;
		out[i] = 0;
	}
	
	for(int i = 0;i < n;i++){
		cin >> val[i].first;
		pval[i] = val[i].first;
		val[i].second = i;
	}
	sort(val.begin(), val.end(), [](auto const& a, auto const& b){//greater<>{}
		return a.first < b.first;
	});
	
	
	for(int i = 0; i < n - 1;i++){
		ll a,b;
		cin >> a >> b;a--; b--;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}
	//show
	dfs(0, 0);//showarr(depth);
	
	for(int i = 0; i < n; i++){
		ll value,  pos;
		tie(value, pos) = val[i];
		
		for(int child: adj[pos]){
			if(value < pval[child]) continue;
			ll ances = lca(pos, findpar(child));
//cout << pos << " " << par[child] << " " << ances << endl;
			ll dist = depth[par[child]] + depth[pos] - 2 * depth[ances];
			//cout << dist << "; "<<endl;
			out[pos] = max(out[pos], dist + out[par[child]]);
			merge(child, pos);
			
			
		}
	}
	//showarr(out);
	cout << out[val[n-1].second];
	
	
	
	
	
		
}