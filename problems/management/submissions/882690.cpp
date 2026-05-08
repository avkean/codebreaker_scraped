#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
#define fi first
#define se second
#define pii pair<int,int>
int n,x,a[200005];
signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cin >> n;
	for (int i = 1; i <= n; i++){
		a[i] = 0;
	}
	for (int i = 1; i <= n-1; i++){
		cin >> x;
		a[x]++;
	}
	for (int i = 1; i <= n; i++){
		cout << a[i] << endl;
	}
}
