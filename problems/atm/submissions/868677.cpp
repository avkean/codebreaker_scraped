// NAM MÔ A DI ĐÀ PHẬT

#include<bits/stdc++.h>
using namespace std;
#pragma GCC optimize("O3","unroll-loops")

// defines
#define int long long
#define inf LLONG_MAX/20
#define fastio() ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define pb push_back
#define pf push_front
#define popb pop_back
#define popf pop_front
#define fr front
#define bk back
#define fi first
#define se second

// typedefs
typedef long long ll;
typedef long double ld;
typedef pair<ll,ll> pi;
typedef pair<string, ll> psi;
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;

/*
 * idea: kosaraju to find scc > merge into one big node + dp where dp[i] represents the cash collected at scc i.
*/ 

const int MAX=500005;

/*
vector<int> adj1[MAX];
vector<int> adj2[MAX];
int into[MAX], out[MAX];
bool vis[MAX];
vector<int> order;
vector<int> curscc;
*/

vector<int> adj1[MAX],adj2[MAX],adj3[MAX];
int sccid[MAX],sccm[MAX],dp[MAX],money[MAX],into[MAX];
bool vis[MAX],check[MAX],has[MAX];
int scccnt=0;
vector<int> order;

// be nguyen cai dong code calico 10
void dfs1(int s){
	vis[s]=1;
	for(int k:adj1[s]){
		if(!vis[k]) dfs1(k);
	}
	order.pb(s);
}

void dfs2(int s, int id){
	sccid[s]=id;
	sccm[id]+=money[s];
	if(check[s]) has[id]=1;
	for(int k:adj2[s]){
		if(sccid[k]==0) dfs2(k,id);
	}
}

signed main(){
    fastio();
    int n,m;
    cin>>n>>m;
    for(int i=0;i<m;i++){
		int x,y;
		cin>>x>>y;
		adj1[x].pb(y);
		adj2[y].pb(x);
	}
	for(int i=1;i<=n;i++){
		cin>>money[i];
	}
	int start,pub;
	cin>>start>>pub;
	for(int i=0;i<pub;i++){
		int publoc;
		cin>>publoc;
		check[publoc]=1;
	}
	for(int i=1;i<=n;i++){
		if(!vis[i]) dfs1(i);
	}
	for(int i=n-1;i>=0;i--){
		int s=order[i];
		if(sccid[s]==0){
			scccnt++;
			dfs2(s,scccnt);
		}
	}
	for(int i=1;i<=n;i++){
		for(int s:adj1[i]){
			if(sccid[i]!=sccid[s]){
				adj3[sccid[i]].pb(sccid[s]);
				into[sccid[s]]++;
			}
		}
	}
	deque<int> dq;
	for(int i=1;i<=scccnt;i++){
		dp[i]=-1;
		if(into[i]==0) dq.pf(i);
	}
	int stscc=sccid[start];
	dp[stscc]=sccm[stscc];
	while(!dq.empty()){
		int cur=dq.fr();
		dq.popf();
		for(int s:adj3[cur]){
			if(dp[cur]!=-1) dp[s]=max(dp[s],dp[cur]+sccm[s]);
			into[s]--;
			if(into[s]==0) dq.pf(s);
		}
	}
	int ans=0;
	for(int i=1;i<=scccnt;i++){
		if(has[i]) ans=max(ans,dp[i]);
	}
	cout<<ans;
    return 0;
}
