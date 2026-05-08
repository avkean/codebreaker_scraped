#include <bits/stdc++.h>
using namespace std;
struct line{
	long long m,c;
	line(){m=0; c=1e18;}
	line(long long M, long long C){
		m=M; c=C;
	}
	long long operator()(long long x){
		return m*x+c;
	}
	bool operator==(line x){
		return x.m==m&&x.c==c;
	}
};
struct node{
	long long s,e,m;
	line sth;
	node *l, *r;
	node(long long S, long long E){
		s=S; e=E; m=(s+e)/2;
		l=r=NULL;
		sth=line();
	}
	void create(){
		if(!l){
			l=new node(s,m);
			r=new node(m+1,e);
		}
	}
	void update(line nl){
		int lft=nl(s)<sth(s),mid=nl(m)<sth(m),rgt=nl(e)<sth(e);
		if(mid) swap(sth,nl);
		if(lft==rgt||s+1==e||nl==line()) return;
		create();
		if(lft!=mid) l->update(nl);
		else if(rgt!=mid) r->update(nl);
	}
	long long query(long long x){
		if(!l) return sth(x);
		else if(x<m) return min(sth(x),l->query(x));
		else return min(sth(x),r->query(x));
	}
} *root[100005];
vector<long long> aa,bb;
vector<int> u,v,w;
int n;
vector<pair<int,long long> > adj[100005];
long long dist[20][100005],best[100005];
int sz[100005],par[100005],del[100005],lvl[100005];
set<pair<long long,int> > distnode[100005];
int dfssize(int x, int p){
	sz[x]=1;
	for(auto i:adj[x]){
		if(!del[i.first]&&i.first!=p) sz[x]+=dfssize(i.first,x);
	}
	return sz[x];
}
int findcent(int x, int p, int tsz){
	for(auto i:adj[x]){
		if(del[i.first]||i.first==p) continue;
		if(sz[i.first]*2>tsz) return findcent(i.first,x,tsz);
	}
	return x;
}
void dfsdist(int x, int p, int l, long long d, int c){
	dist[l][x]=d;
	distnode[c].insert({d,x});
	for(auto i:adj[x]){
		if(del[i.first]||i.first==p) continue;
		dfsdist(i.first,x,l,d+i.second,c);
	}
}
int build(int x, int l){
	x=findcent(x,-1,dfssize(x,-1));
	lvl[x]=l;
	dfsdist(x,-1,l,0,x);
	root[x]=new node(0,100'000'000'005);
	del[x]=1;
	best[x]=1e18;
	for(auto i:adj[x]){
		if(del[i.first]) continue;
		int child=build(i.first,l+1);
		par[child]=x;
	}
	return x;
}
long long ans[100005],vis[100005];
vector<long long> travel(vector<long long> A, vector<int> B, vector<int> U, vector<int> V, vector<int> W){
	swap(aa,A); swap(u,U); swap(v,V); swap(w,W);
	for(auto i:B) bb.push_back(i);
	n=aa.size();
	for(int i=0; i<n-1; i++){
		adj[u[i]].push_back({v[i],w[i]});
		adj[v[i]].push_back({u[i],w[i]});
	}
	int cent=build(0,0);
	par[cent]=-1;
	priority_queue<pair<long long,int>,vector<pair<long long,int> >,greater<pair<long long,int> > > pq;
	pq.push({0,0});
	while(!pq.empty()){
		long long a=pq.top().first;
		int b=pq.top().second;
		pq.pop();
		if(vis[b]) continue;
		vis[b]=1;
		ans[b]=a;
		int cur=b,l=lvl[b];
		while(cur!=-1){
			distnode[cur].erase({dist[l][b],b});
			root[cur]->update(line(bb[b],ans[b]+aa[b]+dist[l][b]*bb[b]));
			if(!distnode[cur].empty()){
				long long nb=root[cur]->query(distnode[cur].begin()->first);
				//if(nb!=best[cur]){
					best[cur]=nb;
					pq.push({nb,distnode[cur].begin()->second});
					//cout << b << ' ' << cur << ' ' <<distnode[cur].begin()->second << ' ' << nb << '\n';
				//}
			}
			l--;
			cur=par[cur];
		}
	}
	vector<long long> ret;
	for(int i=1; i<n; i++) ret.push_back(ans[i]);
	return ret;
}