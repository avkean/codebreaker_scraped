#include <bits/stdc++.h>
using namespace std;
#define int long long
int n,b,a[1000005];
signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cin >> n >> b;
	for (int i = 1; i <= n; i++){
		cin >> a[i];
	}
	if (n-1 > b){
		cout << -1;
		return 0;
	}
	sort(a+1,a+n+1);
	int res = 0;
	for (int i = n-1; i >= 1; i--){
		res += a[n] + a[i];
	}
	cout << res;
}

