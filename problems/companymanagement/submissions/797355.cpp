#include <bits/stdc++.h>
using namespace std;
//this is my code, tyx plagarised
vector<int> adj[500005];
long long arr[500005];
int n;
long long m;
const long long mod=1000000007;
long long dfs(int x){
	long long ret=0;
	for(int i:adj[x]){
		ret+=dfs(i);
	}
	ret=max(ret,arr[x]);
	return ret;
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int tc;
	cin >> tc;
	long long ans=0;
	while(tc--){
    	cin >> n >> m;
    	for(int i=2; i<=n; i++){
    		int p;
    		cin >> p;
    		adj[p].push_back(i);
    	}
    	for(int i=1; i<=n; i++) cin >> arr[i];
    	ans+=dfs(1)%mod*m%mod;
    	ans%=mod;
    	for(int i=0; i<=n; i++){
    	    adj[i].clear();
    	    arr[i]=0;
    	}
	}
	cout << ans;
}
