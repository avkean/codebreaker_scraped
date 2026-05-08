#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
#define fi first
#define se second
#define pii pair<int,int>
int n,u,v,l,r, a[1000005],d[1000005];
signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cin >> n >> u;
	for (int i = 1; i <= n; i++){
		cin >> a[i];
		d[i] = 0;
	}
	d[n+1] = 0;
	while(u--){
		cin >> l >> r >> v;
		d[l] += v;
		d[r+1] -= v;
	}
	int di = 0;
	for (int i = 1; i <= n; i++){
		di += d[i];
		cout << a[i] + di << " ";
	}
}
