#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
stack<int> dfs;
int n,m,k,x,y,a[200005],s[200005];
vector<vector<int>> adj;
signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cin >> n >> m >> k;
	for (int i = 0; i <= n; i++){
		adj.push_back({});
		a[i] = 0;
	}
	for (int i = 1; i <= m; i++){
		cin >> x >> y;
		adj[x].push_back(y);
		adj[y].push_back(x);
	}
	int c = 0, start = 1;
	while(start <= n){
		c++;
		bool flag = false;
		while (a[start]!=0){
			start++;
			if (start == n+1){
				flag = true;
				break;
			}
		}
		if (flag){
			break;
		}
		a[start] = c;
		for(auto i: adj[start]){
			if (a[i]==0){
				dfs.push(i);
				a[i] = c;
			}
		}
		while (!dfs.empty()){
			int curr = dfs.top();
			dfs.pop();
			for(auto i: adj[curr]){
				if (a[i]==0){
					dfs.push(i);
					a[i] = c;
				}
			}
		}
	}
	for (int i = 1; i <= c; i++){
		s[i] = 0;
	}
	for (int i = 1; i <= n; i++){
		s[a[i]]++;
	}
	sort(s+1,s+c+1);
	int res = 0;
	for (int i = c; i > max(c-k,0LL);i--){
		res += s[i];
	}
	cout << n-res;
}
