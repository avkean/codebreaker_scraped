	/*
	 Problem log:
		Ur average MITM shit. I will use string encryption for ts. Hope it work
	 */

#include <bits/stdc++.h>
#define ll long long
#define vll vector<ll>
#define pll pair<ll,ll>     
using namespace std;

int main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	ll n;
	cin>>n;
	vll arr(n);
	for(ll i = 0; i<n; i++){
		cin>>arr[i];
	}
	vector <string> a(32768), b(32768);
	for(ll i = 0; i<32768; i++){
		vll temp(n);
		for(ll j = 0; j<n; j++){
			ll r = arr[j]&32767;
			temp[j] = __builtin_popcount(i^r);
		}
		ll skib = LLONG_MAX;
		for(ll j = 0; j<n; j++){
			skib = min(skib, temp[j]);
		}
		for(ll j = 0; j<n; j++){
			temp[j] -= skib;
		}
		stringstream ss;	
		copy(temp.begin(), temp.end(), ostream_iterator<ll>(ss));
		a[i] = ss.str();
	}
	for(ll i = 0; i<32768; i++){
		vll temp(n);
		for(ll j = 0; j<n; j++){
			ll r = arr[j]>>15;
			temp[j] = __builtin_popcount(i^r);
		}
		ll skib = 0;
		for(ll j = 0; j<n; j++){
			skib = max(skib, temp[j]);
		}
		for(ll j = 0; j<n; j++){
			temp[j] = skib - temp[j];
		}
		stringstream ss;	
		copy(temp.begin(), temp.end(), ostream_iterator<ll>(ss));
		b[i] = ss.str();
	}
	map<string, ll> m;
	for(ll i = 0; i<32768; i++){
		m[a[i]] ++;
	}
	ll left = -1, right = -1;
	for(ll i = 0; i<32768; i++){
		if(m[b[i]]>0){
			left = i;
			break;
		}
	}
	if(left == -1){
		cout<<-1<<endl;
		return 0;
	}
	for(ll i = 0; i<32768; i++){
		if(a[i] == b[left]){
			right = i;
			break;
		}
	}
	ll res = right + (left<<15);
	cout<<res<<endl;
	return 0;
}
																	  
