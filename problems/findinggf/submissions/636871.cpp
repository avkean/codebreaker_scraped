#include<bits/stdc++.h>
#define ll long long
using namespace std;

struct ok {
	int gf;
	int time;
};

int main(){
	ll n;
	cin>>n;
	vector<ll> t(n);
	vector<ll> mon(n);
	vector<ll> ri(n);
	for(ll i=0;i<n;i++){
		cin>>mon[i]>>ri[i]>>t[i];
	}
	ll m,r;
	cin>>m>>r;
	vector<vector<pair<ll,ll>>> dp(r+1,vector<pair<ll,ll>>(m+1,{-1,INT_MAX}));
	dp[0][0] = {0,0};
	for(int i=0;i<n;i++){
		for(int rizz=r;rizz>=0;rizz--){
			for(int money=m;money>=0;money--){
				if(dp[rizz][money].first == -1)continue;
				ll newr = rizz+ri[i];
				ll newm = money+mon[i];
				if(newm<=m and newr<=r){
					ll newg = dp[rizz][money].first+1;
					ll newt = dp[rizz][money].second+t[i];
					if(newg>dp[newr][newm].first){
						dp[newr][newm].first = newg;
						dp[newr][newm].second = newt;
					}else if(newg==dp[newr][newm].first){
						dp[newr][newm].second = 
						min(dp[newr][newm].second,newt);
					}
				}
			}
		}
	}
	ll ansg = 0;
	ll anst = INT_MAX;
	for(int i=0;i<=r;i++){
		for(int j=0;j<=m;j++){
			if(dp[i][j].first > ansg){
				ansg = dp[i][j].first;
				anst = dp[i][j].second;
			}else if(dp[i][j].first == ansg){
				anst = min(anst,dp[i][j].second);
			}
		}
	}
	cout<<ansg<<" "<<anst;
}