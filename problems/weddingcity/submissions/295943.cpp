#include <bits/stdc++.h>
using namespace std;

#define sf scanf
#define pf printf
#define fi first
#define se second
#define pb push_back
#define sz(x) ((int)x.size())
#define all(x) x.begin(),x.end()
typedef pair<int,int> ii;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

#define maxn 100005

int n,e,vis[maxn],scc[maxn],ind[maxn],outd[maxn],rep[maxn],asnk[maxn],mark[maxn];
vector<int> AL[maxn],RAL[maxn],AL2[maxn],to[maxn];
stack<int> s;

void dfs(int u){
	vis[u]=true;
	for(int v:AL[u]){
		if(!vis[v])dfs(v);
	}
	s.push(u);
}

void dfs2(int u,int c){
	scc[u]=c;
	for(int v:RAL[u]){
		if(scc[v]==-1)dfs2(v,c);
	}
}

void dfs3(int u,int r){
	if(asnk[u]!=-1)to[r].pb(asnk[u]);
	else if(sz(AL2[u])==0){
		asnk[u]=u;
		to[r].pb(u);
	}
	else{
		for(int v:AL2[u]){
			dfs3(v,r);
			asnk[u]=asnk[v];
		}
	}
}

int main(){
	sf("%d%d",&n,&e);
	for(int i=0;i<e;++i){
		int a,b;sf("%d%d",&a,&b);
		AL[a].pb(b);
		RAL[b].pb(a);
	}
	for(int i=0;i<n;++i){
		if(!vis[i])dfs(i);
	}
	int cnt=0;
	memset(scc,-1,sizeof scc);
	while(!s.empty()){
		int u=s.top();s.pop();
		if(scc[u]==-1){
			rep[cnt]=u;
			dfs2(u,cnt++);
		}
	}
	for(int i=0;i<n;++i){
		for(int j:AL[i]){
			if(scc[i]==scc[j])continue;
			++outd[scc[i]];
			++ind[scc[j]];
			AL2[scc[i]].pb(scc[j]);
		}
	}
	if(cnt==1){
		pf("0\n");
		return 0;
	}
	int src=0,snk=0;
	memset(asnk,-1,sizeof asnk);
	vector<int> l,r;
	for(int i=0;i<cnt;++i){
		if(ind[i]==0){
			++src;
			dfs3(i,i);
			l.pb(i);
		}
		if(outd[i]==0){
			++snk;
			r.pb(i);
		}
	}
	vector<int> dl,dr;
	vector<ii> match;
	for(int i:l){
		for(int j:to[i]){
			if(!mark[j]){
				match.pb({i,j});
				mark[i]=true;
				mark[j]=true;
				break;
			}
		}
		if(!mark[i])dl.pb(i);
	}
	for(int i:r)if(!mark[i])dr.pb(i);
	vector<ii> ans;
	for(int i=0;i<sz(match);++i){
		int a=match[i].se,b=match[(i==sz(match)-1)?0:i+1].fi;
		ans.pb({a,b});
	}
	for(int i:dl){
		if(!dr.empty()){
			ans.pb({dr.back(),i});
			dr.pop_back();
		}
		else ans.pb({r[0],i});
	}
	for(int i:dr)ans.pb({i,l[0]});
	pf("%d\n",sz(ans));
	assert(sz(ans)==max(src,snk));
	for(auto[a,b]:ans)pf("%d %d\n",rep[a],rep[b]);
}
