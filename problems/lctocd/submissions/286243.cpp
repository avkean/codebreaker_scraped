#include <bits/stdc++.h>
using namespace std;
//hohohehe
#define int long long
struct line{
	long long m,c;
	line(): m(0),c(-4e18){}
	line(long long M, long long C): m(M),c(C){}
	int operator()(long long x){return m*x+c;}
	bool operator==(line y){return m==y.m&&c==y.c;}
};
struct node{
	int s,e,m;
	line sth;
	node *l,*r;
	node(int S, int E){
		s=S; e=E; m=(s+e)/2;
		sth=line();
		l=r=nullptr;
	}
	void create(){
		if(l!=nullptr) return;
		l=new node(s,m);
		r=new node(m,e);
	}
	void update(line nl){
		bool ls=nl(s)>sth(s),mid=nl(m)>sth(m),rs=nl(e)>sth(e);
		if(mid) swap(nl,sth);
		if(e-s==1||nl==line()||ls==rs) return;
		create();
		if(ls!=mid) l->update(nl);
		else if(rs!=mid) r->update(nl);
		else return;
	}
	int query(int x){
		if(e-s==1||l==nullptr) return sth(x);
		if(x<m) return max(sth(x),l->query(x));
		else return max(sth(x),r->query(x));
	}
} *root[100005];
vector<pair<int,long long> > adj[100005];
vector<int> cent[100005];
int del[100005],sbtree[100005],parent[100005],dep[100005];
pair<int,long long> dist[20][100005];
long long rem[20][100005];
int dfssize(int x, int p){
	int res=1;
	for(auto [i,j]:adj[x]){
		if(i==p||del[i]) continue;
		res+=dfssize(i,x);
	}
	return sbtree[x]=res;
}
int find_centroid(int x, int sz, int pp){
	for(auto [i,j]:adj[x]){
		if(i==pp||del[i]) continue;
		int bruh=sbtree[i];
		if(bruh*2>sz) return find_centroid(i,sz,x);
	}
	return x;
}
void precomp(int x, int p, int l, int d1, long long d2, int rt, long long re, long long fr, long long beeg){
	dist[l][x]={d1,d2};
	if(re>beeg){
		beeg=re;
		root[rt]->update(line(beeg,d2-beeg*d1));
	}
	rem[l][x]=fr;
	for(auto [i,j]:adj[x]){
		if(i==p||del[i]) continue;
		if(fr==-1) fr=j;
		precomp(i,x,l,d1+1,d2+j,rt,j,fr,beeg);
	}
}
int construct(int x, int sz, int l){
	int hehe=find_centroid(x,sz,-1);
	dep[hehe]=l;
	root[hehe]=new node(0,1000000005);
	precomp(hehe,-1,l,0,0,hehe,0,-1,0);
	del[hehe]=1;
	for(auto [i,j]:adj[hehe]){
		if(!del[i]){
			int yey=construct(i,dfssize(i,-1),l+1);
			cent[hehe].push_back(yey);
			parent[yey]=hehe;
		}
	}
	return hehe;
}
int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int n;
	cin >> n;
	for(int i=0; i<n-1; i++){
		int a,b;
		long long c;
		cin >> a >> b >> c;
		adj[a].push_back({b,c});
		adj[b].push_back({a,c});
	}
	int rt=construct(1,dfssize(1,-1),0);
	parent[rt]=-1;
	int m;
	cin >> m;
	for(int i=0; i<m; i++){
		int x;
		long long y;
		cin >> x >> y;
		long long ans=root[x]->query(y);
		int cur=x;
		while(parent[cur]!=-1){
			cur=parent[cur];
			if(y>=dist[dep[cur]][x].first){
				ans=max(ans,dist[dep[cur]][x].second+root[cur]->query(y-dist[dep[cur]][x].first));
				ans=max(ans,dist[dep[cur]][x].second+(y-dist[dep[cur]][x].first)*rem[dep[cur]][x]);
			}
		}
		cout << ans << '\n';
	}
	return 0;
}
/*5
1 2 1
2 3 100
3 4 1
4 5 1
1
4 1*/
