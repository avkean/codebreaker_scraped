#include <bits/stdc++.h>
using namespace std;
#define ll long long

void solve(){
	ll a, b, m;
	scanf("%lld %lld %lld", &a, &b, &m);
	
	__int128 res = 1;
	__int128 cur = a%m;
	while (b > 0){
		if (b&1) res = (__int128)((res%m)*(cur%m))%m;
		cur = (__int128)((cur%m)*(cur%m))%m;
		b >>= 1;
	}
	
	__int128 ans = res%m;
	ll output = (ll)ans;
	
	//cout << output << "\n";
	printf("%lld\n", output);
}

int main(){
	ll t;
	cin >> t;
	
	while (t-->0) solve();
}