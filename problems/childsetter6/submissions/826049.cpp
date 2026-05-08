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
#include <vector>
#include <deque>
#include <map>
#define SZ(x) int(x.size())
#define FR(i,a,b) for(int i=(a);i<(b);++i)
#define FOR(i,n) FR(i,0,n)
#define FAST ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define A first
#define B second
#define mp(a,b) make_pair(a,b)
typedef long long LL;
typedef long double LD;
typedef std::pair<int,int> PII;
typedef std::pair<LL,LL> PLL;
using namespace std;

const LL MAXN=2030, MOD=998244353;
vector<LL> adj[MAXN];
LL a[MAXN];
LL dp[MAXN][MAXN]; //node, val
LL pref[MAXN][MAXN]; //node, pref[val]
LL prod[MAXN];
bool incyc[MAXN], vis[MAXN];

struct dsu{
    vector<LL> p,s;
    dsu(LL n){
        p.resize(n);
        s.resize(n);
        FOR(i,n){
			p[i]=i;
			s[i]=1;
        }
    }
    LL f(LL x){
        if(p[x]==x) return x;
        return p[x]=f(p[x]);
    }
    void u(LL a,LL b){
        a=f(a); b=f(b);
        if (a==b) return;
        if (s[a]<s[b]) swap(a,b);
        p[b]=a;
        s[a]+=s[b];
    }
};


void dfs(LL u, LL par, LL val){
	dp[u][val]=1;
	for (LL v:adj[u]){
		if (v==par) continue;
		if (incyc[v]) continue; //root tree at nodes in cyc, calc later
		dfs(v,u,val);
		dp[u][val]=(dp[u][val]*pref[v][val])%MOD;
	}
	pref[u][val]=(pref[u][val-1]+dp[u][val])%MOD;
	//cout<<u<<" "<<val<<" "<<dp[u][val]<<"\n";
}

signed main(){
	FAST;
	LL n,m; cin>>n>>m;
    FR(i,1,n+1){
		cin>>a[i];
		adj[a[i]].push_back(i);
	}
	
	dsu d(n+1);
	vector<vector<LL> > cyc;
	FR(i,1,n+1){
		if (d.f(i)==d.f(a[i]) && !vis[i]){
			vector<LL> cur;
			LL u=a[i];
			do{
				vis[u]=true;
				incyc[u]=true;
				cur.push_back(u);
				u=a[u];
			} while (u!=a[i]);
			cyc.push_back(cur);
		}
		else d.u(i,a[i]);
	}
    
    LL k=SZ(cyc);
	FOR(j,k){
		vector<LL> c=cyc[j];
		FR(i,1,m+1){
			LL temp=1;
			for (LL u:c){
				dfs(u,-1,i);
				temp=(temp*dp[u][i])%MOD;
			//pref[u][i]=(pref[u][i-1]+dp[u][i])%MOD;
			}
			prod[j]=(prod[j]+temp)%MOD;
		}
	}
	LL ans=1;
	FOR(j,k) ans=(ans*prod[j])%MOD;
	cout<<ans;
	return 0;
}