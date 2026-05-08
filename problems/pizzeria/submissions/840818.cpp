//Segment Tree is a State of Mind
#include <bits/stdc++.h>
using namespace std;
#define debug(x) cerr<<#x<<" is "<<x<<endl;
#define debugp(x,y) cerr<<#x<<' '<<#y<<" is "<<x<<' '<<y<<endl;
#define debugl(x) cerr<<#x<<" is ";for(auto p:x)cerr<<p<<" ";cerr<<endl;
#define debugpl(x) cerr<<#x<<" is ";for(auto p:x)cerr<<p.first<<" "<<p.second<<" , ";cerr<<endl;

#define int long long
typedef vector<int> vi;
typedef pair<int,int> pii;
typedef pair<int,pii> ipii;
#define pb push_back
#define fi first
#define se second
#define sz(x) (int)(x).size()
#define rdint(x,y) rnd()%(y-x+1)+x

const int inf=4e18+5;
const int mod=1e9+7;
const int mod2=998244353;
const int mod3=1e9+9;
const int maxn=2e5+5;

struct node{
	
	int s,e,m,v;
	node *l=nullptr,*r=nullptr;
	
	node(int S,int E){
		s=S,e=E,m=(s+e)/2;
		v=inf;
	}
	
	void cre(){
		if(s==e)return;
		l=new node(s,m);
		r=new node(m+1,e);
	}
	
	void ud(int p,int x){
		if(s==e){
			v=x;
			return;
		}
		if(l==nullptr)cre();
		if(p<=m)l->ud(p,x);
		else r->ud(p,x);
		v=min(l->v,r->v);
	}
	
	int qr(int S,int E){
		if(s==S&&e==E)return v;
		if(l==nullptr)cre();
		if(E<=m)return l->qr(S,E);
		else if(S>m)return r->qr(S,E);
		else return min(l->qr(S,m),r->qr(m+1,E));
	}
	
};

signed main(){
	ios_base::sync_with_stdio(0);cin.tie(0);
	int n,q;cin>>n>>q;
	int a[n+1];
	node *lr=new node(1,maxn),*rl=new node(1,maxn);
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=n;i++){
		lr->ud(i,a[i]+i);
		rl->ud(i,a[i]-i);
	}
	while(q--){
		int t;cin>>t;
		if(t==1){
			int p,x;cin>>p>>x;
			lr->ud(p,x+p);
			rl->ud(p,x-p);
		}else{
			int x;cin>>x;
			cout<<min(lr->qr(x,maxn)-x,rl->qr(1,x)+x)<<'\n';
		}
	}	
}
