#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
	ll n, m;
	cin >> n >> m;
	
	vector <ll> e;
	for (ll i = 0; i < n; ++i){
		ll num;
		cin >> num;
		if (num%2 == 0) e.push_back(num);
	}
	
	sort(e.begin(), e.end(), greater<ll>());
	
	ll sum = 0;
	for (ll i = 0; i < min(m, (ll)e.size()); ++i) sum += e[i];
	
	cout << sum << "\n";
}