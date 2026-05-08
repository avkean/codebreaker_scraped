#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
	ll n = 5;
	ll sum = 0;
	ll rm = LLONG_MAX;
	for (ll i = 0; i < n; ++i){
		ll s;
		cin >> s;
		sum += s;
		rm = min(rm, s);
	}
	sum += (100 - rm);
	cout << sum << "\n";
}