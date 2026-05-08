#include <bits/stdc++.h>
#define int long long
using namespace std;
typedef pair<int,int> pii;

int limit = 500000001;
signed main() {
	int n,m,h; cin>>n>>m>>h;
	vector<pii> adj[n];
	for(int i=0;i<n-1;i++) {
		for(int j=0;j<h;j++) {
			int a,b; cin>>a>>b;
			if(a>i)adj[i].push_back({a,b});
		}
	}
	
	int ans[n][m]; memset(ans,0,sizeof(ans));
	int pans[n][m]; memset(ans,0,sizeof(ans));
	ans[0][0]=1;
	for(int i=0;i<n-1;i++) {
		int cur=0;
		for(int j=0;j<m;j++) {
			cur+=ans[i][j];
			pans[i][j]=cur;
		}
		for(pii e: adj[i]) {
			int v=e.first, w=e.second;
			for(int j=w;j<m;j++) {
				ans[v][j] += pans[i][j-w];
				if(ans[v][j] > limit) ans[v][j] = limit;
			}
		}
	}
	
	/*for(int i=0;i<n;i++) {
		for(int j=0;j<m;j++)cout<<ans[i][j]<<" ";
		cout<<"\n";
	}*/
	for(int i=0;i<m;i++) cout<<ans[n-1][i]<<" ";
}