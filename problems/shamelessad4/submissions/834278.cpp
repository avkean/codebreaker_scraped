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
const int maxn=3e5+5;	

int fexp(int x,int y){
	if(y==0)return 1;
	if(y==1)return x%mod3;
	int m=y/2;
	int z=fexp(x,m)%mod3;
	return ((z*z)%mod3*fexp(x,y%2))%mod3;
}	

struct node{
	
	int s,e,m,vs,vx,z;
	node *l=nullptr,*r=nullptr;
	
	node(int S,int E){
		s=S,e=E,m=(s+e)/2;
		vs=0,vx=1,z=1;
	}
	
	void cre(){
		if(s==e)return;
		l=new node(s,m);
		r=new node(m+1,e);
	}
	
	void prop(){
		if(z==1)return;
		z%=mod3;
		vs*=z;
		vx*=fexp(z,(e-s+1));
		vs%=mod3,vx%=mod3;
		if(s!=e){
			if(l==nullptr)cre();
			l->z%=mod3;r->z%=mod3;
			l->z*=z;
			l->z%=mod3;
			r->z*=z;
			r->z%=mod3;
		}
		z=1;	
	}
	
	void rd(int p,int x){
		if(s==e){
			vs=x,vx=x;
			return;
		}
		if(l==nullptr)cre();
		if(p<=m)l->rd(p,x);
		else r->rd(p,x);
		vs=(l->vs+r->vs)%mod3;
		vx=(l->vx*r->vx)%mod3;
	}
	
	void ud(int S,int E,int k){
		if(s==S&&e==E){
			prop();
			z%=mod3;
			z*=k;
			z%=mod3;
			return;
		}
		if(l==nullptr)cre();
		prop();
		if(E<=m)l->ud(S,E,k);
		else if(S>m)r->ud(S,E,k);
		else l->ud(S,m,k),r->ud(m+1,E,k);
		l->prop(),r->prop();
		vx=((l->vx)%mod3*(r->vx)%mod3)%mod3;
		vs=((l->vs)%mod3+(r->vs)%mod3)%mod3;
	}
	
	int qrx(int S,int E){
		prop();
		if(s==S&&e==E)return vx%mod3;
		if(l==nullptr)cre();
		if(E<=m)return (l->qrx(S,E))%mod3;
		else if(S>m)return (r->qrx(S,E))%mod3;
		else return (l->qrx(S,m)%mod3*(r->qrx(m+1,E))%mod3)%mod3;
	}
	
	int qrs(int S,int E){
		prop();
		if(s==S&&e==E)return vs;
		if(l==nullptr)cre();
		if(E<=m)return l->qrs(S,E);
		else if(S>m)return r->qrs(S,E);
		else return (l->qrs(S,m)+r->qrs(m+1,E))%mod3;
	}
	
}*root=new node(1,200005);
		

signed main(){
	ios_base::sync_with_stdio(0);cin.tie(0);
	int n,q;cin>>n>>q;
	for(int i=1;i<=n;i++){
		int x;cin>>x;
		root->rd(i,x);
	}
	/*for(int i=1;i<=n;i++){
		debug(root->qrs(i,i));
	}*/
	while(q--){
		int t,s,e;cin>>t>>s>>e;
		if(t==1){
			int k;cin>>k;
			root->ud(s,e,k);
		}else if(t==2)cout<<(root->qrs(s,e))%mod3<<'\n';
		else cout<<(root->qrx(s,e))%mod3<<'\n';
	}
}
