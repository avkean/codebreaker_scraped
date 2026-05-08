#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll exp(ll a, ll b){
	ll res = 1;
	ll base = a;
	while (b > 0){
		if (b&1) res *= base;
		base = base*base;
		b >>= 1;
	}
	return res;
}
int main(){
	ll n;
	cin >> n;
	while (n--){
		ll a, b;
		cin >> a >> b;
		cout << exp(a, b) << "\n";
	}
}