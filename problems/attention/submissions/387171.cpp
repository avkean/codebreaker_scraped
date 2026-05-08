#include <bits/stdc++.h>
using namespace std;

#define pi pair<int, int>
#define pii pair<int, pi>
#define fi first
#define se second
#ifdef _WIN32
#define getchar_unlocked _getchar_nolock
#endif
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

long long bm[19][(1<<19)];
int n, m, e;
bitset<1<<19>bs;
vector<int> adj[19];

long long dp(int s, int e, int msk){
	if(s == e && !msk)return 1;
	if(!(msk >> s & 1))return 0;
	if(bm[s][msk] != -1)return bm[s][msk];
	bm[s][msk] = 0;
	for(auto i : adj[s]){
		
			bm[s][msk]+=dp(i, e, msk ^ (1 << s));
	}
	if(__builtin_popcount(msk) <= 2)bm[s][msk] = min(bm[s][msk], 1ll);
	return bm[s][msk];
}

void solve(){
	cin >>n >> m;
	while(m--){
		int a,b; cin >> a >> b;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}
	long long ans=0;
	for(int j=0;j<n;j++){
		bool f = 0;
		memset(bm, -1, sizeof(bm));
		for(int i=0;i<(1<<n);i++){
			if(__builtin_popcount(i) <= 2 || bs[i])continue;
			if(i >> j & 1){
				
				ans += dp(j, j, i);
				bs[i] = 1;
				//cout << j << ' ' << i << ' ' << dp(j, j, i) << '\n';
			}
		}
	}
	cout << ans / 2;
}

main(){
	ios::sync_with_stdio(0);cin.tie(0);
	int tc = 1;
	//cin >> tc;
	for(int tc1=1;tc1<=tc;tc1++){
		// cout << "Case #" << tc1 << ": ";
		solve();
	}
}
