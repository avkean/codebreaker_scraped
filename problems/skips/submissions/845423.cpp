#include<bits/stdc++.h>
using namespace std;
#pragma GCC optimize("O3","unroll-loops")
#pragma GCC target("avx2","bmi","bmi2","lzcnt","popcnt")

#define bp '\n'
#define ll long long
#define all(a) a.begin(), a.end()
#define ss(a) a.size()
#define inp(a) for(auto &i : a) cin >> i;
#define inpPair(a) for(auto &[r, c] : a) cin >> r >> c;
#define MX INT_MAX
#define MN INT_MIN
#define LMX LLONG_MAX
#define LMN LLONG_MIN
#define F first
#define S second
int n, d;
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n >> d;
    vector<ll> vt(n), curFuel(n, -1);
    inp(vt);
    curFuel[0] = vt[0];
    curFuel[1] = vt[1];
    for(ll i=2;i<n;i+=2){
    	curFuel[i] = curFuel[i-2] - d;
    	if(curFuel[i] < 0) break;
    	curFuel[i] += vt[i];
	}
	for(ll i=3;i<n;i+=2){
		curFuel[i] = curFuel[i-2] - d;
    	if(curFuel[i] < 0) break;
    	curFuel[i] += vt[i];
	}
	//for(auto i : curFuel) cout << i << " "; cout << bp;

	ll mx = -1;
	for(ll i=n-1;i>=0;--i){
		if(curFuel[i] > 0) mx = max(mx, (curFuel[i]/d)*2 + i);
	}
	cout << mx;
}