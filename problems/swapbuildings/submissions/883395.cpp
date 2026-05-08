#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
#define fi first
#define se second
#define pii pair<int,int>
unordered_map<int,int> m;
int n, a[500005];
signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cin >> n;
	for (int i = 1; i <= n; i++){
		cin >> a[i];
		m[a[i]]++;
	}
	int res = 0;
	for (int i = 1; i <= n; i++){
		res += n-m[a[i]];
	}
	cout << res/2;
}
