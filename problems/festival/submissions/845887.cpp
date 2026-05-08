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

//#include "festival.h"


std::vector<int> max_coupons(int a, std::vector<int> P, std::vector<int> T) {
	ll A=a,n=SZ(P);
	vector<int>one,other;
	rep(i,0,n){
		if(T[i]==1)one.pb(i);
		else other.pb(i);
	}
	sort(ALL(one), [&](const auto& i, const auto& j) {//exchange argument
			return P[i]<P[j];
    });
	sort(ALL(other), [&](const auto& i, const auto& j) {//exchange argument
			return (ll)P[i]*(ll)T[i]*(ll)(T[j]-1)<(ll)P[j]*(ll)T[j]*(ll)(T[i]-1);
    });
    
    vector<int>ans;
    ll sum=0;
    rep(i,0,n)sum+=P[i];
    
    ll id=0;
    while(id<SZ(other)){
		if(A<=(A-P[other[id]])*T[other[id]]){
			A=(A-P[other[id]])*T[other[id]];
			ans.pb(other[id]);
			id++;
		}else{
			break;
		}
		if(A>=sum){
			ans=other;
			for(auto x:one)ans.pb(x);
			return ans;
		}
	}
	
	other.erase(other.begin(),other.begin()+id);
	
	int lg=40,freq[5];
	memset(freq,0,sizeof freq);
	vector<int>tmp;
	for(auto x:other){
		if(freq[T[x]]>=lg)continue;
		freq[T[x]]++;
		tmp.pb(x);
	}
	
	other=tmp;
	int mx=SZ(other);
	ll dp[mx+1][mx+1];//in first i item, buy exactly j, stores max tokens
	memset(dp,-1,sizeof dp);
	dp[0][0]=A;
	rep(i,0,mx){
		rep(j,0,mx)dp[i+1][j]=dp[i][j];
		rep(j,0,mx){
			if(dp[i][j]>=P[other[i]]){
				dp[i+1][j+1]=max(dp[i+1][j+1],(dp[i][j]-P[other[i]])*T[other[i]]);
			}
		}
	}
	
	ll pre[SZ(one)+1];
	memset(pre,0,sizeof pre);
	rep(i,0,SZ(one))pre[i+1]=pre[i]+P[one[i]];

	ll mxcnt=-1,mxi=-1;
	rep(i,0,mx+1){
		if(dp[mx][i]>=0){
			ll cnt=i+upper_bound(pre,pre+SZ(one)+1,dp[mx][i])-pre-1;
			debug(cnt);
			if(cnt>mxcnt){
				mxcnt=cnt;
				mxi=i;
			}
		}
	}
	
	ll curr=mxi;
	vector<int>used;
	for(int i=mx-1;i>=0;i--){
		if(dp[i+1][curr]==dp[i][curr])continue;
		used.pb(other[i]);
		curr--;
	}

	reverse(ALL(used));
	for(auto x:used)ans.pb(x);
	rep(i,0,mxcnt-mxi)ans.pb(one[i]);
	return ans;
}
//if buying a coupon later than an earlier one is better, then the original order is alr suboptimal
//when buying coupons got 2 phases, first one increase your tokens, second one decrease your tokens
//obviously if increase tokens just greedily take
//when each choice decreases tokens, can do dp[i][j] = in first i coupons, buy exactly j coupons, stores max tokens
//We will obv buy T[1] coupons the last, and for T[i] where i>1, notice we can at most buy O(log(A)) coupons
//A tokens -> T[i]*(A-P[i]) tokens
//A-x tokens -> T[i]*(A-x-P[i]) -> x is multiplied by T[i] each time and grows exponentially
//your loss each time you buy is multiplied by T[i], so your 2nd dimension is logarithmic in size at most
//then just binary search how much T[1] coupons can be brought
