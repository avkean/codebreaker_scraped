#include<bits/stdc++.h>
using namespace std;
 
typedef long long ll;

#define fi first
#define se second
#define pii pair<int,int>
#define pll pair<long long,long long>
#define pb push_back
#define debug(x) cerr<<#x<<"="<<x<<endl
#define inf 1ll<<60
#define rep(i,a,b) for (ll i=a;i<(b);i++)
#define MP make_pair
#define mod (ll)998244353
#define SZ(x) (int(x.size()))
#define ALL(x) x.begin(),x.end()
#define endl "\n" 
ll lowbit(ll x) {return x&(-x);}

const ll maxn = 2e5+5;
pll dp[maxn];
ll pre[maxn],T[maxn];
ll N,K;

//f(x) = min weakness after x bombs, is convex due to diminimishing returns of bombs
//give penalties for dropping bombs g(x) = f(x) + c*x

struct line{
	ll m,c,cnt;
	ll eval(ll x){
		return m*x+c;
	}
};
struct cht{
	deque<line>dq;
	long double poi(line a,line b){
		return (long double)(a.c-b.c)/(b.m-a.m);
	}
	void insert(line i){
		if(!dq.empty() and dq.back().m==i.m){
			if(dq.back().c > i.c)dq.pop_back();
			else return;
		}
		while(SZ(dq)>=2 and poi(dq.back(),i) <= poi(dq[SZ(dq)-2],dq.back()))dq.pop_back();
		dq.pb(i);
	}
	pll query(ll x){
		while(SZ(dq)>=2 and dq[0].eval(x)>=dq[1].eval(x))dq.pop_front(); 
		//if equal, choose newer line, ensures max bomb count picked when same dp value
		//To reach point i optimally, u need >= bombs used to reach a closer point j
		return MP(dq[0].eval(x),dq[0].cnt);
	}
};
pll wqs(ll lambda){
	rep(i,0,N+1)dp[i] = {pre[i],0ll};
	cht ch;
	ch.insert({-T[1], 0, 0});
	rep(i,1,N+1){
		auto res = ch.query(i);
		ll val = res.fi + pre[i] + lambda;
		if(val<=dp[i].fi) dp[i] = {val, res.se+1};
		if(i<N) ch.insert({-T[i+1],dp[i].fi-pre[i]+i*T[i+1],dp[i].se});
	}
	return dp[N];
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>N>>K;
	rep(i,1,N+1){
		cin>>T[i];
		pre[i]=pre[i-1]+T[i];
	}
	
	ll lo = 0, hi = 1e15; //total weakness ~ N * Tmax
	while(lo<hi){
		ll mid = (lo+hi+1)/2;
		if(wqs(mid).se>=K)lo=mid;
		else hi=mid-1;
	}
	
	cout<<wqs(lo).fi-K*lo<<endl;
	return 0;
}
