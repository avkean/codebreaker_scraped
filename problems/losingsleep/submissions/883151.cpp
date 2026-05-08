#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
#define fi first
#define se second
#define pii pair<int,int>
int n;
signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cin >> n;
	int res = LLONG_MAX;
	for (int i = 0; i <= 63;i++){
		int p = pow(2,i), q = n/p;
		if (q == 0) break;
		res = min(res, q+i+n%p);
	}
	cout << res;
}
