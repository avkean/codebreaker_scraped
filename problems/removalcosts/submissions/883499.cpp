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
#define A firsts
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

//2,3,5,4,1
//1,1,2,0,0
//p[1]=5, p[2]=1, p[3]=2, p[4]=4, p[5]=3
//min possible cost for removing i = |i-p[i]| if p[i]<i
//								   = 0 		  if p[i]>=i
//achievable because math and greedy trust
//when =-1, vector of values that are unused, vector of positions that are -1
//precomp factorial. for each element, calc. #possible places that are smaller than it

const LL MAXN=2e5+5, MOD=998244353;
LL fac[MAXN];

void init(){
	fac[1]=1;
	FR(i,2,MAXN) fac[i]=(fac[i-1]*i)%MOD;
}

signed main(){
	FAST;
	LL t; cin>>t;
	init();
	while (t--){
		LL n; cin>>n;
		vector<LL> a(n+1),uv,up;
		bool u[n+1];
		memset(u,0,sizeof(u));
		
		LL ans=0;
		FR(i,1,n+1){
			cin>>a[i];
			if (a[i]>i) ans=(ans+a[i]-i)%MOD;
			else if (a[i]==-1) up.push_back(i);
			if (a[i]!=-1) u[a[i]]=true;
		}
		FR(i,1,n+1) if (!u[i]) uv.push_back(i);
		
		if (up.empty()){
			cout<<ans<<"\n";
			continue;
		}
		
		vector<LL> pref;
		pref.push_back(0);
		FOR(i,SZ(up)) pref.push_back(pref.back()+up[i]);
		
		LL id=0, base=ans;
		ans=0;
		FOR(i,SZ(uv)){
			//cout<<"t: "<<ans<<" "<<uv[i]<<"\n";
			while (id+1<SZ(pref) && up[id]<uv[i]) id++;
			LL tmp=(id*uv[i]-pref[id])%MOD;
			tmp=(tmp*fac[SZ(uv)-1])%MOD;
			ans=(ans+tmp)%MOD;
		}
		base=(base*fac[SZ(uv)])%MOD;
		ans=(ans+base)%MOD;
		cout<<ans<<"\n";
	}
	return 0;
}