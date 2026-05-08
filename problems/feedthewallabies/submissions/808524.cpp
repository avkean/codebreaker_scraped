#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pll pair<long long, long long>
#define mp make_pair
#define pb push_back
#define f first
#define s second
#define endl '\n'
#define ld long double
#define sz(x) static_cast<int>((x).size())
#define i5 tuple<int,int,int,int,int>
#define all(x) x.begin(), x.end()
#define iii tuple<int,int,int>
#define eb emplace_back

signed main(){
	int n, m, x;cin>>n>>m>>x;
	vector<vector<pll>> al(n+1);
	for(int i=0;i<m;i++){
		int a,b,c;cin>>a>>b>>c;
		al[a].pb({b, c});
		al[b].pb({a, c});
	}
	vector<vector<int>> dist(n+1, vector<int>(x, 1e12));
	priority_queue<iii, vector<iii>,greater<iii>> pq;
	pq.push({0, 1, 0});
	while(!pq.empty()){
		auto [cd, cn, cr] = pq.top();pq.pop();
		if(dist[cn][cr] < cd)continue;
		for(auto [to, w] : al[cn]){
			if(dist[to][(cr + w) % x] <= cd + w)continue;
			dist[to][(cr+w)%x]=cd+w;
			pq.push({cd+w, to, (cr+w)%x});
		}
	}
	for(int i=1;i<=n;i++){
		cout<<(dist[i][0] >= 1e12? -1 : dist[i][0])<<' ';
	}
}
