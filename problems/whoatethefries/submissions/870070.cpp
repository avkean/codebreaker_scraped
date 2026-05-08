#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
	ll a,b;
	cin >> a >> b;
	if(a==b) {
		cout << "-1";
	}
	else {
		ll ans=6-a-b;
		cout << ans;
	}
}