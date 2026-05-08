#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
#define fi first
#define se second
#define pii pair<int,int>
int n,x[1005];
signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cin >> n;
	for (int i = 1; i <= n; i++){
		cin >> x[i];
	}
	int res = LLONG_MAX;
	for (int j = 1; j <= 1000; j++){
		int temp = 0;
		for (int i = 1; i <= n; i++){
			temp += (x[i]-j)*(x[i]-j);
		}
		res = min(res,temp);
	}
	cout << res;
}
