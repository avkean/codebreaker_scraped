#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <iostream>
#include <iomanip>
#include <limits.h>
#include <set>
#include <string>
#include <queue>
#include <stack>
#include <unordered_map>
#include <unordered_set>
#include <deque>
#include <map>
#include <chrono>
#include <random>
#include <bitset>
#include <tuple>
#include <cassert>
#define SZ(x) (LL)(x.size())
#define FR(i,a,b) for(LL i=(a);i<(b);++i)
#define FOR(i,n) FR(i,0,n)
#define FAST ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define A first
#define B second
#define mp(a,b) make_pair(a,b)
typedef long long LL;
typedef long double LD;
typedef unsigned long long ULL;
typedef unsigned __int128 U128;
typedef __int128 I128;
typedef std::pair<int,int> PII;
typedef std::pair<LL,LL> PLL;
typedef std::pair<LD,LD> PLD;
using namespace std;

//escalation
//di=1 -> dsu

const LL MAXN=1e5+5, LG=20;
vector<PLL> adj[MAXN];
LL par[LG][MAXN], depth[MAXN], dis[MAXN];
LL ans[MAXN];
LL d[MAXN];

void dfs(LL u, LL p){
    par[0][u]=p;
    dis[u]+=d[u];
    for (PLL pp: adj[u]){
        if (pp.A==p) continue;
        depth[pp.A]=depth[u]+1;
        dis[pp.A]=dis[u];
        dfs(pp.A,u);
    }
}

LL lca(LL a, LL b){
    if(depth[a]<depth[b]) swap(a,b);
    int d=depth[a]-depth[b];
    FOR(i,LG) if (d&(1LL<<i)) a=par[i][a];
    if(a==b) return a;

    for(int i=LG-1; i>=0; i--){
        if(par[i][a]!=par[i][b]){
            a=par[i][a];
            b=par[i][b];
        }
    }
    return par[0][a];
}

LL dist(LL a, LL b){
    LL c=lca(a,b);
    return dis[a]+dis[b]-2*dis[c]+d[c];
}

LL p[MAXN];
PLL e[MAXN];

LL f(LL x){
	if (p[x]==x) return x;
	return p[x]=f(p[x]);
}

void un(LL a, LL b, LL &best){
    a=f(a);
    b=f(b);
    if (a==b) return;

    p[b]=a;
    LL x[4]={e[a].A, e[a].B, e[b].A, e[b].B};
    PLL cur=mp(x[0],x[1]);
    LL bestd=dist(x[0],x[1]);
    
    FOR(i,4) FOR(j,i){
		LL dd=dist(x[i], x[j]);
		//cout<<"dd: "<<dd<<"\n";
		if (dd>bestd){
			cur=mp(x[i],x[j]);
			bestd=dd;
		}
	}
    e[a]=cur;
    best=max(best, bestd);
}

signed main(){
	FAST;
	LL n,q; cin>>n>>q;
	
	vector<pair<LL,PLL> > edges(n-1);
	FOR(i,n-1){
		LL u,v,l; cin>>u>>v>>l;
		edges[i].A=l;
		edges[i].B.A=u;
		edges[i].B.B=v;
		adj[u].push_back(mp(v,l));
		adj[v].push_back(mp(u,l));
	}
	LL mx=0;
	FR(i,1,n+1){
		cin>>d[i];
		mx=max(mx,d[i]);
	}
	dfs(1,0);
    FR(j,1,LG) FR(i,1,n+1){
		if (par[j-1][i]!=-1) par[j][i]=par[j-1][par[j-1][i]];
	}
 
    vector<PLL> qn(q);
    FOR(i,q){
        cin>>qn[i].A;
        qn[i].B=i;
    }

    sort(edges.begin(), edges.end());
    sort(qn.begin(), qn.end());
    
    FR(i,1,n+1){
		p[i]=i;
		e[i]=mp(i,i);
	}
	
    LL id=-1, best=mx;
    FOR(i,q){
		LL ex=qn[i].A, idx=qn[i].B;
		//cout<<idx<<": "<<ex<<"\n";
		while (id+1<SZ(edges) && edges[id+1].A<=ex){
			id++;
			//cout<<"add: "<<edges[id].A<<" "<<edges[id].B.A<<" "<<edges[id].B.B<<"\n";
			un(edges[id].B.A, edges[id].B.B,best);
		}
		ans[idx]=best;
	}

    FOR(i,q) cout<<ans[i]<<"\n";
    return 0;
}
