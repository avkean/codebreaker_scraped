#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
#define fi first
#define se second
#define pii pair<int,int>
int n,x;
signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cin >> n;
	int res = 0;
	for (int i = 1; i <= n; i++){
		cin >> x;
		res += (x>=10000);
	}
	cout << res;
}
