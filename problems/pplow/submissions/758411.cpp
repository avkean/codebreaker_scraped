/*
 Problem log:
 x is small so create vector pairs of slices of y ranges for each of the i from 1 to x
 Lol it's wrong somewhere
 Oops missing case when the i pair got completely overlapped by the previous pairs. Btw update comparing with the current longest r not previous r.
 */

#include <bits/stdc++.h>
#define ll long long
#define vll vector<ll>
#define pll pair<ll,ll>     
using namespace std;

int main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	ll x, y, q;
	cin>>x>>y>>q;
	vector <vector<pll>> arr(x);
	for(ll i = 0; i<q; i++){
			ll xll, yll, xur, yur;
			cin>>xll>> yll>> xur>> yur;
			for(ll j = xll-1; j<=xur-1; j++){
					arr[j].push_back({yll, yur});
			}
	}
	ll res = 0;
	for(ll i = 0; i<x; i++){
		if(arr[i].empty())continue;
		sort(arr[i].begin(),arr[i].end());
		ll l = arr[i][0].first, r = arr[i][0].second;
		for(ll j = 1; j<(ll)arr[i].size(); j++){
			if(arr[i][j].second<=r){
				continue;
			}
			if(arr[i][j].first<=r){
				r = arr[i][j].second;
			}else{
				res += r - l + 1;
				l = arr[i][j].first;
				r = arr[i][j].second;
			}
		}
		res+= r-l+1;
	}
	cout<<res<<endl;
	return 0;
}
                                                                  
