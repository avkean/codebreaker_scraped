#include <bits/stdc++.h>
using namespace std;

#define int long long
#define pb push_back
#define all(x) (x).begin(),(x).end()

const int off=300000000001;
vector<pair<int,int>>adjlist[300000];
int pre[300000];
int cur=0;
int dist[300000];
int range[300000];
bool have[300000];

struct node{
	int s,e,m,lazy=0;
	pair<int,int>v;
	node *l,*r;
    node(int S,int E){
		s=S;e=E;m=(s+e)/2;
		v={-off,-off};
		if(s!=e){
			l=new node(s,m);
			r=new node(m+1,e);
		}
	}
	void prop(){
		if(lazy==0)return;
		v.first+=lazy;
		if(s!=e){
			l->lazy+=lazy;
			r->lazy+=lazy;
		}
		lazy=0;
	}
	void update1(int S,int val,int idx){
		if(s==e){
			v={val,idx};
			return;
		}else if(S<=m)l->update1(S,val,idx);
		else r->update1(S,val,idx);
		v=max(l->v,r->v);
	}
	void update(int S,int E,int val){
		if(s==S&&e==E){
			lazy+=val;
			return;
		}
		if(E<=m)l->update(S,E,val);
		else if(S>m)r->update(S,E,val);
		else{
			l->update(S,m,val);
			r->update(m+1,E,val);
		}
		l->prop();r->prop();
		v=max(l->v,r->v);
	}
	pair<int,int> query(int S,int E){
		prop();
		if(s==S&&e==E)return v;
		else if(E<=m)return l->query(S,E);
		else if(S>m)return r->query(S,E);
		else return max(l->query(S,m),r->query(m+1,E));
	}
}*root;

void dfs(int x,int p){
	pre[x]=range[x]=cur;
	cur++;
	for(auto i:adjlist[x]){
		if(i.first==p)continue;
		dist[i.first]=dist[x]+i.second;
		dfs(i.first,x);
		range[x]=range[i.first];
	}
}

int32_t main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	int n,q;cin>>n>>q;
	root=new node(0,n-1);
	for(int i=1;i<n;i++){
		int a,b,l;cin>>a>>b>>l;
		adjlist[a].pb({b,l});
		adjlist[b].pb({a,l});
	}
	dfs(0,-1);
	for(int i=0;i<n;i++)root->update1(pre[i],dist[i],i);
	while(q--){
		int type,a;cin>>type>>a;
		if(type==2){have[a]=false;root->update(pre[a],range[a],off);}
		else{
			if(have[a]){cout<<-1<<'\n';continue;}
			pair<int,int>ans=root->query(pre[a],range[a]);
			root->update(pre[ans.second],range[ans.second],-off);
			have[ans.second]=true;
			cout<<ans.second<<'\n';
		}
	}
}
