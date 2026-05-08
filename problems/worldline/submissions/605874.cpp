#include <bits/stdc++.h>
using namespace std;
#define iloop(x, n) for (long long i = x; i < n; ++i)
#define jloop(x, n) for (long long j = x; j < n; ++j)
#define kloop(x, n) for (long long k = x; k < n; ++k)
#define dloop(x, n) for (long long d = x; d >= n; --d)
#define ll long long
#define pll pair<long long, long long>
#define pii pair<int, int>
#define iii tuple<int, int, int>
#define vi vector<int>
#define mp make_pair
#define pb push_back
#define f first
#define s second
#define int long long
#define g0(a) get<0>(a)
#define g1(a) get<1>(a)
#define g2(a) get<2>(a)
#define g3(a) get<3>(a)
#define dg(x) cout << #x << ": " << x << endl
#define all(x) x.begin(), x.end()
#define flag cout << "HERE" << endl;
#define FASTIO               \
    ios::sync_with_stdio(false); \
	cin.tie(0);              \
    cout.tie(0);
#define prt(x) \
    cout << "Vector " << #x << endl << ":"; \
    for (auto it : x) cout << it << " "; \
    cout << endl;
#define ppr(x) \
    cout << "Pair " << #x << endl << ":";\
    cout << x.first << " " << x.second << endl;

const int mod = 998244353;

vector<vector<pll>> al(100005);
vi topo;
int vis[100005], inv[100005], one[100005], zer[100005];
void dfs(int x){
	vis[x] = true;
	for (auto it : al[x]){
		if (vis[it.f]) continue;
		vis[it.f] = true;
		dfs(it.f);
	}
	topo.pb(x);
}


int32_t main(){
	FASTIO
	int n; cin >> n;
	iloop(1, n+1){
		int s; cin >> s;
		jloop(0, s){
			int a, w; cin >> a >> w;
			al[i].pb({a, w});
		}
	}
	dfs(1);
	for (auto x : topo){ 
		for (int i = al[x].size() - 1; i >= 0; i--){
			auto it = al[x][i];
			int ch = it.f;
			inv[x] = (inv[x] + inv[ch]) % mod;
			if (it.s) inv[x] = (inv[x] + zer[ch]) % mod;
			inv[x] = (inv[x] + (one[ch] + it.s) * zer[x]) % mod;
			zer[x] = (zer[x] + zer[ch] + (!it.s)) % mod;
			one[x] = (one[x] + one[ch] + it.s) % mod;
		}
	}
	/*iloop(1, n+1) {
		printf("%lld : mem = %lld, one = %lld, zer = %lld\n", i, inv[i], one[i], zer[i]);
	}*/
	cout << inv[1];
}
