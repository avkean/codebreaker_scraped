#include <bits/stdc++.h>
#define pii pair<int,int>
#define pli pair<ll,int>
#define plii pair<ll,pii>
#define ll long long
using namespace std;

const int MAX=1e5+5;
const ll INF=1LL<<50;

int N,M,K;
vector<pii> adj[MAX];
vector<plii> edg;
bool A[MAX];
priority_queue<plii,vector<plii>,greater<>> pq;
priority_queue<pli,vector<pli>,greater<>> pq0;
ll dst[MAX];
int par[MAX];
vector<pli> V0,V1;

int main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>N>>M>>K;
	for (int i=0;i<M;++i){
		int a,b,w;cin>>a>>b>>w;--a,--b;
		adj[a].push_back({b,w});
		adj[b].push_back({a,w});
		edg.push_back({w,{a,b}});
	}
	for (int i=0;i<K;++i){
		int a;cin>>a;--a;
		A[a]=1;
	}
	ll ans=0;
	for (int i=0;i<N;++i) if (A[i]) pq.push({0,{i,i}});
	fill_n(dst,N,INF);
	fill_n(par,N,-1);
	while (pq.size()){
		auto [d,pr]=pq.top();
		auto [x,i]=pr;
		pq.pop();
		if (d>=dst[x]) continue;
		dst[x]=d;
		par[x]=i;
		for (auto [y,w]:adj[x]){
			pq.push({d+w,{y,i}});
		}
	}
	
	ll m=INF;
	int p,q;
	for (auto [w,pr]:edg){
		auto [a,b]=pr;
		if (par[a]==par[b]) continue;
		if (w+dst[a]+dst[b]<m) m=w+dst[a]+dst[b],p=par[a],q=par[b];
	}
	ans+=m;
	
	m=INF;
	for (auto [w,pr]:edg){
		auto [a,b]=pr;
		if (par[a]==par[b]) continue;
		if (par[a]==p||par[a]==q) continue;
		if (par[b]==p||par[b]==q) continue;
		m=min(m,w+dst[a]+dst[b]);
	}
	ans+=m;
	
	fill_n(dst,N,INF);
	pq0.push({0,p});
	while (pq0.size()&&V0.size()<2){
		auto [d,x]=pq0.top();
		pq0.pop();
		if (d>=dst[x]) continue;
		if (x!=p&&x!=q&&A[x]) V0.push_back({d,x});
		dst[x]=d;
		for (auto [y,w]:adj[x]){
			pq0.push({d+w,y});
		}
	}
	
	fill_n(dst,N,INF);
	pq0.push({0,q});
	while (pq0.size()&&V1.size()<2){
		auto [d,x]=pq0.top();
		pq0.pop();
		if (d>=dst[x]) continue;
		if (x!=p&&x!=q&&A[x]) V1.push_back({d,x});
		dst[x]=d;
		for (auto [y,w]:adj[x]){
			pq0.push({d+w,y});
		}
	}
	
	if (V0.size()&&V1.size()){
		if (V0[0].second!=V1[0].second) ans=min(ans,V0[0].first+V1[0].first);
		else{
			if (V0.size()>=2) ans=min(ans,V0[1].first+V1[0].first);
			if (V1.size()>=2) ans=min(ans,V0[0].first+V1[1].first);
		}
	}
	if (ans<INF) cout<<ans<<'\n';
}
