#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
#define fi first
#define se second
#define pii pair<int,int>
int n,m,a[1000005];
signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cin >> n >> m;
	for (int i = 1; i <= m; i++){
		cin >> a[i];
	}
	int res = 0;
	a[m+1] = n;
	a[0] = 1;
	for (int i = 1; i <= m+1; i++){
		res += abs(a[i]-a[i-1]);
	}
	cout << res;
}
