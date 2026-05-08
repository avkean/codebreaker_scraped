#include <bits/stdc++.h>
using namespace std;

#ifdef DEBUG
#define dbg(...) printf(__VA_ARGS__);
#define getchar_unlocked getchar
#else
#define dbg(...)
#endif
#define sf scanf
#define pf printf
#define fi first
#define se second
#define pb push_back
#define sz(x) (int)x.size()
#define mnto(x,y) x=min(x,(__typeof__(x))y)
#define mxto(x,y) x=max(x,(__typeof__(x))y)
#define INF 1023456789
#define LINF (LLONG_MAX-1)
#define all(x) x.begin(), x.end()
#define disc(x) sort(all(x));x.resize(unique(all(x))-x.begin());
typedef long long ll;
typedef long double ld;
typedef pair<int,int> ii;
typedef pair<int,ll> il;
typedef tuple<int, int, int> iii;
typedef tuple<int, int, int, int> iiii;
typedef vector<int> vi;
typedef vector<ii> vii;
mt19937 rng(time(0));

#define mod 1073741823
#define maxn 200005

int n,q,a[maxn],pos[maxn];
int p[maxn][20],dep[maxn];
int par[maxn],sub[maxn],head[maxn];
bool done[maxn],good[maxn],insub[maxn];
ll dist[maxn],d[maxn];
vector<il> pdist[maxn],udist[maxn];
vector<ll> pdistpfx[maxn],udistpfx[maxn];
vii AL[maxn];
vi AL2[maxn],nodes[maxn];

void dfs0(int u){
	for(auto[v,w]:AL[u]){
		if(p[u][0]==v)continue;
		d[v]=d[u]+w;
		dep[v]=dep[u]+1;
		p[v][0]=u;
		dfs0(v);
	}
}

int lca(int a,int b){
	if(dep[a]<dep[b])swap(a,b);
	for(int k=19;k>=0;--k){
		if(p[a][k]!=-1&&dep[p[a][k]]>=dep[b])a=p[a][k];
	}
	if(a==b)return a;
	for(int k=19;k>=0;--k){
		if(p[a][k]!=p[b][k])a=p[a][k],b=p[b][k];
	}
	return p[a][0];
}

inline ll fdist(int a,int b){
	//pf("lca: %d %d %d\n",a,b,lca(a,b));
	return d[a]+d[b]-2*d[lca(a,b)];
}

void dfs(int u,int p){
	sub[u]=1;
	for(auto[v,w]:AL[u]){
		if(v==p||done[v])continue;
		dfs(v,u);
		sub[u]+=sub[v];
	}
}

int decomp(int u,int pv){
	int c=u;
	dfs(u,-1);
	while(true){
		bool val=true;
		for(auto[v,w]:AL[c]){
			if(!done[v]&&sub[v]<sub[c]&&sub[v]>sub[u]/2){
				c=v;val=false;break;
			}
		}
		if(val)break;
	}
	dist[u]=0;
	par[c]=pv;
	done[c]=true;
	for(auto[v,w]:AL[c]){
		if(!done[v]){
			AL2[c].pb(decomp(v,c));
		}
	}
	return c;
}

void dfs2(int u,int p){
	for(auto[v,w]:AL[u]){
		if(!insub[v]||v==p)continue;
		dist[v]=dist[u]+w;
		dfs2(v,u);
	}
}

void decomp2(int u){
	nodes[u].pb(u);
	insub[u]=true;
	for(int v:AL2[u]){
		decomp2(v);
		for(int x:nodes[v]){
			head[x]=v;
			nodes[u].pb(x);
			insub[x]=true;
		}
	}
	for(int i:nodes[u]){
		insub[i]=false;
		ll dist=fdist(u,i);
		//pf("%d %d: %lld\n",u,i,dist);
		udist[u].pb({pos[i],dist});
		pdist[head[i]].pb({pos[i],dist});
	}
}

//inline bool cmp(il a,il b){
	//return pos[a.fi]<pos[b.fi];
//}

void print(){
	for(int i=1;i<=n;++i){
		pf("%d:\n",i);
		pf("udist: ");
		for(auto[x,y]:udist[i])pf("(%d %lld) ",x,y);
		pf("\n");
		pf("pdist: ");
		for(auto[x,y]:pdist[i])pf("(%d %lld) ",x,y);
		pf("\n");
	}
}

int main(){
	//freopen("2.in","r",stdin);
	sf("%d%d",&n,&q);
	for(int i=1;i<=n;++i){
		sf("%d",&a[i]);
		pos[a[i]]=i;
	}
	for(int i=0;i<n-1;++i){
		int u,v,w;
		sf("%d%d%d",&u,&v,&w);
		AL[u].pb({v,w});
		AL[v].pb({u,w});
	}
	p[1][0]=-1;
	dfs0(1);
	for(int k=1;k<20;++k){
		for(int i=1;i<=n;++i){
			if(p[i][k-1]==-1)p[i][k]=-1;
			else p[i][k]=p[p[i][k-1]][k-1];
			//pf("%d ",p[i][k]);
		}
		//pf("\n");
	}
	decomp(1,-1);
	int rt=0;
	for(int i=1;i<=n;++i){
		if(par[i]==-1)rt=i;
	}
	decomp2(rt);
	//print();
	for(int i=1;i<=n;++i){
		sort(all(pdist[i]));
		for(auto[u,v]:pdist[i]){
			if(pdistpfx[i].empty())pdistpfx[i].pb(v);
			else pdistpfx[i].pb(pdistpfx[i].back()+v);
		}
		sort(all(udist[i]));
		for(auto[u,v]:udist[i]){
			if(udistpfx[i].empty())udistpfx[i].pb(v);
			else udistpfx[i].pb(udistpfx[i].back()+v);
		}
	}
	ll ans=0;
	while(q--){
		int t;sf("%d",&t);
		if(t==1){
			int l,r,v;sf("%d%d%d",&l,&r,&v);
			//l=(ans&mod)^l;
			//r=(ans&mod)^r;
			//v=(ans&mod)^v;
			vector<int> pars;
			int tmp=v;
			while(tmp!=-1){
				pars.pb(tmp);
				tmp=par[tmp];
			}
			reverse(all(pars));
			pars.pb(-1);
			ans=0;
			for(int i=0;i<pars.size()-1;++i){
				int p=pars[i],u=pars[i+1];
				
				int idxr=upper_bound(all(udist[p]),il(r,LINF))-udist[p].begin()-1;
				if(idxr!=-1)ans+=udistpfx[p][idxr];
				int idxl=lower_bound(all(udist[p]),il(l,-LINF))-udist[p].begin()-1;
				if(idxl!=-1)ans-=udistpfx[p][idxl];
				
				int idxr2,idxl2;
				if(u!=-1){
					idxr2=upper_bound(all(pdist[u]),il(r,LINF))-pdist[u].begin()-1;
					if(idxr2!=-1)ans-=pdistpfx[u][idxr2];
					idxl2=lower_bound(all(pdist[u]),il(l,-LINF))-pdist[u].begin()-1;
					if(idxl2!=-1)ans+=pdistpfx[u][idxl2];
				}
				else idxr2=idxl2=0;
				
				int idx=lower_bound(all(udist[p]),il(pos[v],-LINF))-udist[p].begin();
				ans+=(ll)(idxr-idxl-idxr2+idxl2)*(udist[p][idx].se);
			}
			pf("%lld\n",ans);
		}
		else{
			int x;sf("%d",&x);
			//x=(ans&mod)^x;
			int tmp=a[x];
			while(tmp!=-1){
				int idx=lower_bound(all(udist[tmp]),il(x,-LINF))-udist[tmp].begin();
				udist[tmp][idx].fi=x+1;
				if(idx<udist[tmp].size()-1&&udist[tmp][idx+1].fi==x+1){
					udistpfx[tmp][idx]+=udist[tmp][idx+1].se-udist[tmp][idx].se;
					swap(udist[tmp][idx],udist[tmp][idx+1]);
				}
				
				if(par[tmp]!=-1){
					int idx=lower_bound(all(pdist[tmp]),il(x,-LINF))-pdist[tmp].begin();
					pdist[tmp][idx].fi=x+1;
					if(idx<pdist[tmp].size()-1&&pdist[tmp][idx+1].fi==x+1){
						pdistpfx[tmp][idx]+=pdist[tmp][idx+1].se-pdist[tmp][idx].se;
						swap(pdist[tmp][idx],pdist[tmp][idx+1]);
					}
				}
				tmp=par[tmp];
			}
			
			tmp=a[x+1];
			while(tmp!=-1){
				int idx=lower_bound(all(udist[tmp]),il(x+1,-LINF))-udist[tmp].begin();
				udist[tmp][idx].fi=x;
				
				if(par[tmp]!=-1){
					int idx=lower_bound(all(pdist[tmp]),il(x+1,-LINF))-pdist[tmp].begin();
					pdist[tmp][idx].fi=x;
				}
				tmp=par[tmp];
			}
			swap(a[x],a[x+1]);
			swap(pos[a[x]],pos[a[x+1]]);
		}
		
	}
}

/*
5 5
4 5 1 3 2
4 2 4
1 3 9
4 1 4
4 5 2
1 1 5 4
1 1 3 3
2 3
2 2
1 1 3 3
*/
