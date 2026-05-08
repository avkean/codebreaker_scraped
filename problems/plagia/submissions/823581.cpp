#include <bits/stdc++.h>
using namespace std;

#define int long long
#define pb push_back
#define all(x) (x).begin(),(x).end()

struct node{
	int s,e,m,arr[30],lazy=0;
	node *l,*r;
	node(int S,int E){
		s=S;e=E;m=(s+e)/2;
		if(s!=e){
			l=new node(s,m);
			r=new node(m+1,e);
		}
	}
	void prop(){
		if(lazy==0)return;
		for(int i=0;i<30;i++){
			if(lazy&(1<<i)){
				arr[i]=e-s+1-arr[i];
			}
		}
		if(s!=e){
			l->lazy^=lazy;
			r->lazy^=lazy;
		}
		lazy=0;
	}
		
	void update(int X,int V){
		for(int i=0;i<30;i++){
			if(V&(1<<i))arr[i]++;
		}
		if(s==e)return;
		if(X<=m)l->update(X,V);
		else r->update(X,V);
	}
	void add(int S,int E,int val){
		if(s==S&&e==E){
			lazy^=val;
			return;
		}
		if(E<=m)l->add(S,E,val);
		else if(S>m)r->add(S,E,val);
		else{
			l->add(S,m,val);
			r->add(m+1,E,val);
		}
		l->prop();r->prop();
		for(int i=0;i<30;i++){
			arr[i]=l->arr[i]+r->arr[i];
		}
	}
	int query(int S,int E){
		prop();
		if(s==S&&e==E){
			int sum=0;
			for(int i=0;i<30;i++){
				sum+=arr[i]*(1<<i);
			}
			return sum;
		}else if(E<=m)return l->query(S,E);
		else if(S>m)return r->query(S,E);
		else{
			return l->query(S,m)+r->query(m+1,E);
		}
	}
}*root;

int32_t main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	int n,m;cin>>n>>m;
	root=new node(0,n-1);
	for(int i=0;i<n;i++){
		int a;cin>>a;
		root->update(i,a);
	}
	for(int i=0;i<m;i++){
		int type;cin>>type;
		if(type){
			int a,b,c;cin>>a>>b>>c;
			root->add(a,b,c);
		}else{
			int a,b;cin>>a>>b;
			cout<<root->query(a,b)<<'\n';
		}
	}
}
