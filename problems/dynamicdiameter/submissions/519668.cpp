#include <bits/stdc++.h>
using namespace std;
vector<int> adj[100005];
vector<pair<pair<int,int>,long long> > eds;
struct node{
	int s,e,m;
	pair<long long,int> val;
	long long lazy;
	node *l,*r;
	node(int S, int E){
		s=S; e=E; m=(s+e)/2;
		val={0,e}; lazy=0;
		if(s!=e){
			l=new node(s,m);
			r=new node(m+1,e);
		}
	}
	void prop(){
		if(lazy&&s!=e){
			l->val.first+=lazy;
			l->lazy+=lazy;
			r->val.first+=lazy;
			r->lazy+=lazy;
			lazy=0;
		}
	}
	void update(int S, int E, long long V){
		if(S<=s&&e<=E){
			val.first+=V;
			lazy+=V;
			return;
		}
		prop();
		if(E<=m) l->update(S,E,V);
		else if(S>m) r->update(S,E,V);
		else l->update(S,m,V),r->update(m+1,E,V);
		val=max(l->val,r->val);
	}
	pair<long long,int> query(int S, int E){
		E=min(E,e);
		if(S<=s&&e<=E) return val;
		prop();
		if(E<=m) return l->query(S,E);
		else if(S>m) return r->query(S,E);
		else return max(l->query(S,m),r->query(m+1,E));
	}
} *root[100005];
int subsz[100005],del[100005],par[100005],lvl[100005];
vector<int> children[100005];
int dfssize(int x, int p){
	subsz[x]=1;
	for(int i:adj[x]){
		if(i==p||del[i]) continue;
		subsz[x]+=dfssize(i,x);
	}
	return subsz[x];
}
int findcent(int x, int p, int tsz){
	for(int i:adj[x]){
		if(i==p||del[i]) continue;
		if(subsz[i]*2>tsz) return findcent(i,x,tsz);
	}
	return x;
}
int pre[20][100005],pos[20][100005];
int dfs(int x, int p, int l, int cur){
	cur++;
	pre[l][x]=cur;
	for(int i:adj[x]){
		if(i==p||del[i]) continue;
		cur=dfs(i,x,l,cur);
	}
	pos[l][x]=cur;
	return cur;
}
int build(int x, int l){
	x=findcent(x,-1,dfssize(x,-1));
	lvl[x]=l;
	int num=dfs(x,-1,l,0);
	root[x]=new node(1,num);
	del[x]=1;
	for(int i:adj[x]){
		if(del[i]) continue;
		children[x].push_back(i);
		int kid=build(i,l+1);
		par[kid]=x;
	}
	return x;
}
priority_queue<long long> ds,ded;
long long diam[100005];
void add(int x, long long v){
	int a,b;
	tie(a,b)=eds[x].first;
	int cur=(lvl[a]>lvl[b]?b:a);
	while(cur){
		ded.push(diam[cur]);
		int l=lvl[cur];
		if(pre[l][a]>pre[l][b]) swap(a,b);
		root[cur]->update(pre[l][b],pos[l][b],v);
		pair<long long,int> yay=root[cur]->val,yey={0,-1};
		int lo=0,hi=children[cur].size()-1,mid;
		while(lo<hi){
			mid=(lo+hi+1)/2;
			if(pre[l][children[cur][mid]]<=yay.second) lo=mid;
			else hi=mid-1;
		}
		if(lo) yey=max(yey,root[cur]->query(1,pre[l][children[cur][lo]]-1));
		if(lo!=(int)children[cur].size()-1){
			yey=max(yey,root[cur]->query(pos[l][children[cur][lo]]+1,1e9));
		}
		diam[cur]=yay.first+yey.first;
		ds.push(diam[cur]);
		cur=par[cur];
	}
}
int32_t main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,q;
    long long w;
    cin >> n >> q >> w;
    for(int i=0; i<n-1; i++){
		int a,b;
		long long c;
		cin >> a >> b >> c;
		adj[a].push_back(b);
		adj[b].push_back(a);
		eds.push_back({{a,b},c});
	}
	build(1,0);
	for(int i=0; i<n; i++) ds.push(0);
	for(int i=0; i<n-1; i++){
		add(i,eds[i].second);
	}
	long long last=0;
	while(q--){
		int d;
		long long e;
		cin >> d >> e;
		d=(d+last)%(n-1);
		e=(e+last)%w;
		long long dif=e-eds[d].second;
		eds[d].second=e;
		add(d,dif);
		while(!ded.empty()&&ds.top()==ded.top()){
			ds.pop();
			ded.pop();
		}
		last=ds.top();
		cout << last << '\n';
	}
}
