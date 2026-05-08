#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pll pair<int, int>
#define mp make_pair
#define pb push_back
#define f first
#define s second
#define endl '\n'
#define ld long double
#define sz(x) static_cast<int>((x).size())
#define i3 tuple<int,int,int>
#define all(x) x.begin(), x.end()
signed main(){
	int n,m,s;cin>>n>>m>>s;
	int sum=0;
	array<int, 2> maxdist={0,0};
	array<vector<int>,2> len;
	for(int i=0;i<s;i++){
		int c;cin>>c;
		sum+=c;
		len[c%2].pb(c);
	}
	sort(all(len[0]));
	sort(all(len[1]));
	maxdist[sum%2]=sum;
	maxdist[!(sum%2)]=(len[1].empty() ? 0 : sum - len[1][0]);
	vector<vector<int>> al(n+1);
	int minlay=1e9;
	for(int i=0;i<m;i++){
		int a,b;
		cin>>a>>b;
		al[a].pb(b);
		al[b].pb(a);
	}
	vector<array<int,2>> dist(n+1, {(int)1e9, (int)1e9});
	dist[1][0]=0;
	queue<pll> q;
	q.push({1, 0});
	while(!q.empty()){
		auto [x, p] = q.front();q.pop();
		for(auto it:al[x]){
			if(dist[it][!p] == 1e9){
				dist[it][!p]=dist[x][p]+1;
				q.push({it, !p});
			}
		}
	}
	for(int i=1;i<=n;i++){
		//printf("i %lld, dist[i] %lld, change[i] %lld, maxdist[0] %lld, maxdist[1] %lld\n", i, dist[i], change[i], maxdist[0], maxdist[1]);
		if(dist[i][0] <= maxdist[0] or dist[i][1] <= maxdist[1]){
			cout<<"Yes\n";
		}
		else cout<<"No\n";
	}
}
