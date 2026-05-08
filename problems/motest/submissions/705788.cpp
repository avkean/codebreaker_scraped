#include <bits/stdc++.h>

using namespace std;

typedef long long ll;

int main(){

	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);

	int t; cin >> t;

	while (t--){

		ll x, a, n, ans = 0;

		cin >> x >> a >> n, n++;

		while (!(n%x)) n/=x, ans++;

		cout << ans << "\n";

	}

}