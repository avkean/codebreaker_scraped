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
#include <chrono>
#include <random>
#include <bitset>
#include <tuple>
#define SZ(x) int(x.size())
#define FR(i,a,b) for(int i=(a);i<(b);++i)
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
using namespace std;

//splits into floor(n/k) layers
//small node -> stores min dist from node i to node i+1
//big node -> stores min dist from l to r+1?

/*
5 14 5 5
0 5 9
5 12 10 
0 7 7
7 12 8
4 7 10 
0 12
0 5
0 7
7 12
0 13
 */
 
const LL MAXN=5e4+4;
vector<PLL> adj[MAXN];
LL gap[MAXN][5][5]; //gap[i][j][h] = ith node=j (mod k) -> (i+1)th node=h (mod k)
LL k,n,m,o;

struct node{
	LL v[5][5];
};

struct segment_tree{
	node st[4*MAXN]; //dist from node i to node j
	node base;
	void init(){
		FOR(j,5){
			FOR(k,5){
				if (j==k) base.v[j][k]=0;
				else base.v[j][k]=1e9;
			}
		}
		
		FOR(i,4*MAXN){
			FOR(j,5) FOR(k,5){
				st[i].v[j][k]=1e9;
			}
		}
	}
	
	node merge(node lf, node rt){
		//st[id*2]->lf to mid, st[id*2+1]->mid+1 to rt
		node ans;
		FOR(i,k) FOR(j,k) ans.v[i][j]=1e9;
		FOR(x1,k) FOR(y1,k) FOR(y2,k) ans.v[x1][y2]=min(ans.v[x1][y2], lf.v[x1][y1]+rt.v[y1][y2]);
		return ans;
	}
	
	void update(LL id, LL lf, LL rt, LL i, LL x, LL r1, LL r2){
		if (i<lf || i>rt) return;
		if (lf==rt){
			st[id].v[r1][r2]=min(st[id].v[r1][r2],x);
			return;
		}
		LL mid=(lf+rt)/2;
		if (i<=mid) update(id*2,lf,mid,i,x,r1,r2);
		else update(id*2+1,mid+1,rt,i,x,r1,r2);
		st[id]=merge(st[id*2],st[id*2+1]);
	}
	node get(LL id, LL lf, LL rt, LL l, LL r){
		if (rt<l || r<lf) return base;
		if (l<=lf && rt<=r) return st[id];
		LL mid=(lf+rt)/2;
		return merge(get(id*2,lf,mid,l,r),get(id*2+1,mid+1,rt,l,r));
	}
};

signed main(){
	FAST;
	cin>>k>>n>>m>>o;
	
	segment_tree seg;
	seg.init();
	FOR(i,MAXN) FOR(x,5) FOR(y,5) gap[i][x][y]=1e9;
	LL n1=n/k+1;
	
	while(m--){
		LL a,b,t; cin>>a>>b>>t;
		LL i=a/k+1;
		gap[i][a%k][b%k]=min(gap[i][a%k][b%k],t);
		seg.update(1,1,n1,i,t,a%k,b%k);
	}
	
	while(o--){
		LL a,b; cin>>a>>b;
		if (a/k>=b/k){
			cout<<-1<<"\n";
			continue;
		}
		if (a/k+1==b/k){
			LL ans=gap[a/k+1][a%k][b%k];
			if (ans>=1e9) cout<<-1<<"\n";
			else cout<<ans<<"\n";
			continue;
		}
		node tmp=seg.get(1,1,n1,a/k+1, b/k);
		LL ans=tmp.v[a%k][b%k];
		/*FOR(i,k){
			FOR(j,k) cout<<tmp[i][j]<<" ";
			cout<<"\n";
		}*/
		
		if (ans>=1e9) cout<<-1<<"\n";
		else cout<<ans<<"\n";
	}
	return 0;
}