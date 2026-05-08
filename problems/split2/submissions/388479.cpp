#include <bits/stdc++.h>
using namespace std;

#define int long long

int deg[1000007];

main(){
	ios_base::sync_with_stdio(0); cin.tie(0);
	
	int n; cin >> n;
	int arr[n]; for (int x = 0; x < n; x++) cin >> arr[x];
	int a, b;
	for (int x = 0; x < n-1; x++){
		cin >> a >> b; a--; b--;
		
		deg[a]++; deg[b]++;
	}
	
	int ans = LLONG_MAX/20;
	for (int x = 0; x < n; x++) if (deg[x] <= 2) ans = min(ans, arr[x]);
	
	cout << ans;
}