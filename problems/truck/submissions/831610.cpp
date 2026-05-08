#include <bits/stdc++.h>
#define pii pair<int,int>
#define ll long long
using namespace std;

const int MAX=1e5+5;
const int LOG=20;
const ll MOD=1e9+7;

vector<pair<int,pii>> adj[MAX];
ll G;
int N,Q;
int L[MAX],R[MAX];
int par[MAX];
int dst[MAX];
int up[LOG][MAX];
ll T[MAX],D[MAX];
int c=0;

struct FT{
	ll A[2*MAX];
	ll qry(int x){
		x=L[x];
		x++;
		ll ans=0;
		while (x>0&&x<2*MAX) ans+=A[x],ans%=MOD,x+=x&-x;
		return ans;
	}
	void upd(int x,ll a){
		x++;
		a=(a+MOD*MOD)%MOD;
		while (x>0&&x<2*MAX) A[x]+=a,A[x]%=MOD,x-=x&-x;
	}
	void upd(int x,int y,ll a){
		upd(y,a);
		upd(x-1,-a);
	}
} *Tpre=new FT(),*Dpre=new FT(),*P1=new FT(),*P1s=new FT(),*P2=new FT();

void dfs(int x,int p,int l){
	up[0][x]=par[x]=p;
	dst[x]=l;
	L[x]=c++;
	for (auto [y,pr]:adj[x]){
		if (y==p) continue;
		auto [t,d]=pr;
		T[y]=t,D[y]=d;
		dfs(y,x,l+1);
	}
	R[x]=c-1;
}

int lca(int a,int b){
	if (dst[b]>dst[a]) swap(a,b);
	for (int k=LOG-1;k>=0;k--) if (up[k][a]!=-1&&dst[up[k][a]]>=dst[b]) a=up[k][a];
	for (int k=LOG-1;k>=0;k--) if (up[k][a]!=up[k][b]) a=up[k][a],b=up[k][b];
	if (a!=b) a=up[0][a],b=up[0][b];
	return a;
}

int main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>N>>G;
	for (int i=0;i<N-1;i++){
		int a,b,t,d;cin>>a>>b>>d>>t;a--,b--;
		adj[a].push_back({b,{t,d}});
		adj[b].push_back({a,{t,d}});
	}
	dfs(0,-1,0);
	for (int k=1;k<20;k++) for (int i=0;i<N;i++){
		int u=up[k-1][i];
		if (u==-1) up[k][i]=u;
		else up[k][i]=up[k-1][u];
	}
	
	for (int i=0;i<N;i++){
		Tpre->upd(L[i],R[i],T[i]);
		Dpre->upd(L[i],R[i],D[i]);
	}
	for (int i=1;i<N;i++){
		P1->upd(L[i],R[i],D[i]*Tpre->qry(par[i]));
		P2->upd(L[i],R[i],T[i]*Dpre->qry(par[i]));
	}
	cin>>Q;
	while (Q--){
		int t;cin>>t;
		if (t==0){
			int a,b,t;cin>>a>>b>>t;a--,b--;
			if (dst[b]>dst[a]) swap(a,b);
			Tpre->upd(L[a],R[a],t-T[a]);
			P1->upd(L[a],R[a],-(t-T[a])*(Dpre->qry(a)));
			P1s->upd(L[a],R[a],t-T[a]);
			P2->upd(L[a],R[a],(t-T[a])*Dpre->qry(par[a]));
			T[a]=t;
		}else{
			int a,b;cin>>a>>b;a--,b--;
			int c=lca(a,b);
			ll ans=0;
			ans+=G*(Dpre->qry(a)+Dpre->qry(b)-2*Dpre->qry(c)+2*MOD),ans%=MOD;
			ans+=P1->qry(a)+P1s->qry(a)*Dpre->qry(a),ans%=MOD;
			
			ans+=MOD*MOD-P1->qry(c)-P1s->qry(c)*Dpre->qry(c),ans%=MOD;
			ans+=MOD-((MOD+Dpre->qry(a)-Dpre->qry(c))*(Tpre->qry(c)))%MOD,ans%=MOD;
			
			ans+=P2->qry(b),ans%=MOD;
			ans+=MOD-P2->qry(c),ans%=MOD;
			ans+=MOD-((MOD+Tpre->qry(b)-Tpre->qry(c))*(Dpre->qry(c)))%MOD,ans%=MOD;
			
			ans+=(MOD+Dpre->qry(a)-Dpre->qry(c))*(MOD+Tpre->qry(b)-Tpre->qry(c)),ans%=MOD;
			cout<<ans<<'\n';
		}
	}/**/
}
