#include<bits/stdc++.h>
using namespace std;
#define int long long
int n, m, mod;
int binpow(int x, int y){
	if (y == 0){
		return 1;
	}
	if (y == 1){
		return x % mod;
	}
	int output;
	if (y%2){
		int res = binpow(x, y/2);
		output = res * res;
		output %= mod;
		output *= x;
		output %= mod;
	}
	else {
		int res = binpow(x, y/2);
		output = res * res;
		output %= mod;
	}
	return output;
}

signed main(){
	cin >> n >> m;
	mod = m * m;
	int ans = binpow(10, n);
	ans /= m;
	cout << ans % m;
}