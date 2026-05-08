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
#define i5 tuple<int,int,int,int,int>
#define all(x) x.begin(), x.end()
#define iii tuple<int,int,int>

vector<vector<int>> dist(15, vector<int>(16385, 1e12));
vector<pll> deli(15, {0, 0});
int c,n,e;
signed main(){
	cin>>c>>n>>e;
	for(int i=0;i<c;i++){
		cin>>deli[i].f>>deli[i].s;
	}
	vector<vector<pll>> al(n+1);
	for(int i=0;i<e;i++){
		int a,b,c;cin>>a>>b>>c;
		al[a].pb({b, c});
		al[b].pb({a, c});
	}
	for(int i=0;i<c;i++){
		priority_queue<pll, vector<pll>,greater<pll>> pq;
		dist[i][deli[i].f]=0;
		pq.push({0, deli[i].f});
		while(!pq.empty()){
			auto [d, c]=pq.top();pq.pop();
			if(dist[i][c] < d)continue;
			for(auto [to, w]:al[c]){
				if(d+w < dist[i][to]){
					dist[i][to]=d+w;
					pq.push({dist[i][to], to});
				}
			}
		}
	}
	/*for(int i=0;i<=c;i++){
		for(int j=0;j<n;j++){
			cout<<dist[i][j]<<" ";
		}
		cout<<endl;
	}
	cout<<endl;*/
	vector<vector<int>> dp(c+1, vector<int>((1<<c), -1e12));
	for(int i=0;i<c;i++){
		dp[i][(1<<i)]=deli[i].s-dist[i][0];
	}
	int ans=0;
	for(int m=1;m<(1<<c);m++){
		for(int i=0;i<c;i++) if((1<<i) & m){
			for (int j=0;j<c;j++) if(!((1<<j)&m)){
				dp[j][m|(1<<j)]=max(dp[j][m|(1<<j)], dp[i][m] - dist[i][deli[j].f] + deli[j].s);
			}
			ans=max(ans, dp[i][m]-dist[i][0]);
			//cout<<"cur node is " << i <<", mask is ";for(int j=0;j<c;j++)cout<<!!((1<<j)&m);
			//cout<<" dp val : " <<dp[i][m]<<endl;
		}
	}
	cout<<ans;
}
