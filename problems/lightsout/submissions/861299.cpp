#include <bits/stdc++.h>
using namespace std;

#include "lightsout.h"

template<typename T>
ostream& operator<<(ostream& os, const vector<T>& v) {
    os << "[";
    for (int i = 0; i < v.size(); ++i) os << v[i] << (i == v.size() - 1 ? "" : ", ");
    return os << "]";
}
void dbg_out() { cerr << endl; }
template<typename Head, typename... Tail>
void dbg_out(Head H, Tail... T) { cerr << ' ' << H; dbg_out(T...); }
#define dbg(...) cerr << "(" << #__VA_ARGS__ << "):", dbg_out(__VA_ARGS__)


typedef long long int ll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef long double ld;
//#define mp make_pair
#define pb push_back
#define eb emplace_back
#define ti tuple<ll,ll,ll>
#define ff first 
#define ss second
#define rep(i,a,b) for(ll i=(a); i<(b); i++)
#define all(x) x.begin(),x.end()
#define sz(a) ((int) (a).size())
#define nl '\n'
#define cma <<','<<
ll mod = 1e9 + 7;
ll inf = 1e18;
const int maxn = 1e5+5;
const ll lg = 20;
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
// inline ld gen_random(ld l, ld r) {
//     return uniform_real_distribution<ld>(l, r)(rng);
// }

int lightsout(int n, int A[], int B[]){
	if (n == 1) {
		flip(0);
		return 1;
	}
    
    vector<vector<int>> adj(n);
    rep(i, 0, n - 1) {
        adj[A[i]].pb(B[i]);
        adj[B[i]].pb(A[i]);
    } 
	vector<int> par(n);
	//first flag: toggle ownself, second flag toggle parent
	vector<array<array<int, 2>, 2>> dp(n);
	rep(i, 0, n) rep(j, 0, 2) rep(k, 0, 2) dp[i][j][k] = n + 1;

	auto dfs = [&](auto self, int u, int p) -> void{
		for (auto c : adj[u]) {
			if (c == p) continue;
			par[c] = u;
			self(self, c, u);
		}

		//leaf node
		if (sz(adj[u]) == 1 && u != 0) {
			rep(i, 0, 2) rep(j, 0, 2) {
				dp[u][i][j] = (i + j == 1 ? i : n + 1);
			}
			return;
		}

		rep(i, 0, 2) rep(j, 0, 2) {
			if (u == 0 && j == 1) continue;

			vector<ll> v(2, inf);
			v[0] = 0;

			for (auto c : adj[u]) {
				if (c == p) continue;

				vector<ll> nv(2, inf);
				rep(k, 0, 2) {
					nv[0] = min(nv[0], dp[c][k][i] + v[k]);
					nv[1] = min(nv[1], dp[c][k][i] + v[1 - k]);
				}
				v = nv;
			}
			dp[u][i][j] = min(1LL * dp[u][i][j], i + v[(1 + i + j) % 2]);
		}
	};
	dfs(dfs, 0, -1);

	vector<int> ans(n);
	if (dp[0][1][0] < dp[0][0][0]) ans[0] = 1;

	auto dfs2 = [&](auto self, int u, int p, int i, int j) -> void{
		vector<int> child;
		for (auto c : adj[u]) {
			if (c != p) child.pb(c);
		}
		int m = sz(child);
		vector<vector<ll>> nv(m + 1, vector<ll>(2, inf));
		vector<vector<bool>> chosen(m + 1, vector<bool>(2, false));
		nv[0][0] = 0;

		rep(x, 1, m + 1) {
			int c = child[x - 1];
			rep(k, 0, 2) {
				if (dp[c][k][i] + nv[x - 1][k] < nv[x][0]) {
					nv[x][0] = dp[c][k][i] + nv[x - 1][k];
					chosen[x][0] = k;
				}
				if (dp[c][k][i] + nv[x - 1][1 - k] < nv[x][1]) {
					nv[x][1] = dp[c][k][i] + nv[x - 1][1 - k];
					chosen[x][1] = k;
				}
			}
		}

		int cur_p = (1 + i + j) % 2;
		for (int x = m; x >= 1; x--) {
			int c = child[x - 1];
			if (chosen[x][cur_p]) {
				ans[c] = 1;
				self(self, c, u, 1, i);
				cur_p = 1 - cur_p;
			} else {
				self(self, c, u, 0, i);
			}
		}
	};
	dfs2(dfs2, 0, -1, ans[0], 0);

	int tot = 0;
	rep(i, 0, n) {
		if (ans[i]) {
			flip(i);
			tot++;
		}
	}
	return tot;
}

