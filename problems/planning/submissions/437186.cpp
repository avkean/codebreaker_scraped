#include <bits/stdc++.h>
using namespace std;

#define int long long
#define MAX 100007

int n, k, minans; 
vector<int> adj[MAX];

int dfs(int x, int p){
	vector<int> save;
	for (int y : adj[x]){ if (y == p) continue;
		save.push_back(dfs(y, x));
	}
	
	sort(save.begin(), save.end(), greater<int>());
	int ans = 1;
	for (int y = 0; y < min(k, ((int)save.size())); y++){
		ans += save[y];
	}
	
	return ans;
}

main(){
	cin >> n >> minans;
	
	int tmp;
	for (int x = 1; x < n; x++){
		cin >> tmp; tmp--;
		
		adj[x].push_back(tmp);
		adj[tmp].push_back(x);
	}
	
	int l = 0, r = n-1, ans = 0;
	
	while (l <= r){
		int m = (l+r)/2;
		
		k = m;
		
		int save = dfs(0, -1);
		
		if (save >= minans){
			ans = m;
			r = m-1;
		}
		else{
			l = m+1;
		}
	}
	cout << ans;
	
}
