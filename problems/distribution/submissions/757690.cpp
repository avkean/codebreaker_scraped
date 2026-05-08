#include <bits/stdc++.h>
#define ll long long
#define vll vector<ll>
#define pll pair<ll,ll>     
using namespace std;
vll arr;
vector <pair<ll, pll>> res, res2;
void perm1(pll mask, ll a, ll b, ll i, ll n){
	if(i == n){
		res.push_back({a-b, mask});
		return;
	}
	ll temp = mask.first, tempb = mask.second;
	temp |= (1<<i);
	tempb |= (1<<i);
	perm1({temp, mask.second}, a+arr[i], b, i+1, n);
	perm1({mask.first, tempb}, a, b+arr[i], i+1, n);
	perm1(mask, a, b, i+1, n);
}
void perm2(pll mask, ll a, ll b, ll i, ll n, ll z){
	if(i==n){
		res2.push_back({b-a, mask});
		return;
	}
	ll temp = mask.first, tempb = mask.second;
	temp |= (1<<(i-z));
	tempb |= (1<<(i-z));
	perm2 ({temp, mask.second}, a+arr[i], b, i+1, n, z);
	perm2 ({mask.first, tempb}, a, b+arr[i],i+1, n, z);
	perm2 (mask, a, b, i+1, n, z);
}
int main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	ll n;
	cin>>n;
	arr.resize(n);
	for(ll i = 0; i<n; i++){
		cin>>arr[i];
	}
	n = min(29LL,n);
	ll z = n/2;
	perm1({0,0},0,0,0, z);
	perm2({0,0},0,0,z,n,z);
	sort(res.begin(), res.end());
	ll flag = 0;
	for(auto [i, j]:res2){
		pair <ll, pll> key = {i, {0LL, 0LL}};
		auto val = lower_bound(res.begin(), res.end(), key);
		if(val != res.end()){
			if(val->first == i){
				if((val->second.first!=0||j.first!=0)&&(val->second.second!=0||j.second!=0)){
					flag = 1;
					cout<<__builtin_popcountll(val->second.first)+__builtin_popcountll(j.first)<<endl;
					for(ll i = 0; i<z; i++){
						if(val->second.first&(1<<i)){
							cout<<i+1<<" ";
						}
					}
					for(ll i = z; i<n; i++){
						if(j.first&(1<<(i-z))){
							cout<<i+1<<" ";
						}
					}
					cout<<endl;
					cout<<__builtin_popcountll(val->second.second)+__builtin_popcountll(j.second)<<endl;
					for(ll i = 0; i<z; i++){
						if(val->second.second&(1<<i)){
							cout<<i+1<<" ";
						}
					}
					for(ll i = z; i<n; i++){
						if(j.second&(1<<(i-z))){
							cout<<i+1<<" ";
						}
					}
					cout<<endl;
					break;
				}
			}
		}
	}
	if(flag==0){
		cout<<-1<<endl;
	}
	return 0;
}
                                                                  
