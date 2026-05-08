#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
	int n; cin>>n;
	int adj[n][n];
	for (int i = 0;i<n;i++) for (int j = 0;j<n;j++) cin>>adj[i][j];
	for (int k = 0;k<n;k++) {
		for (int i = 0;i<n;i++) {
			for (int j = 0;j<n;j++) {
				adj[i][j] = max(adj[i][j],min(adj[i][k],adj[k][j]));
			}
		}
	}
	int ans = adj[0][1];
	for (int i = 0;i<n;i++) {
		for (int j = 0;j<n;j++) {
			if (i!=j) {
				ans = min(ans,adj[i][j]);
			}
		}
	}
	cout<<ans;
	return 0;
}
