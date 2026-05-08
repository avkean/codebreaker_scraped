#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef deque<int> dqi;
typedef pair<ll, ll> pll;

#define ppf pop_front
#define pf push_front
#define pb push_back
#define fr first
#define sc second
#define all(a) a.begin(), a.end()
#define sr(a) sort(all(a))
#define sz(a) a.size()
#define rep(x, a, b) for(auto x=a;(a<b?x<b:x>b);(a<b?x++:x--))
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)

const int MAXN = 2e5+5;

vi g[MAXN];
int disc[MAXN], low[MAXN], timer;
int n, m;
int ans = -1;

void dfs(int u, int p) {
	disc[u] = low[u] = ++timer;
	int chc = 0, cuc = 0;
	for (int v : g[u]) {
		if (v == p) continue;
		if (!disc[v]) {
			chc++;
			dfs(v, u);
			mnto(low[u], low[v]);
			if (p != -1 && low[v] >= disc[u]) cuc++;
		} else mnto(low[u], disc[v]);
	}
	if (p == -1) mxto(ans, chc);
	else if (cuc > 0) mxto(ans, cuc+1);
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	cin >> n >> m;
	rep(i, 0, m) {
		int a, b;
		cin >> a >> b;
		g[a].pb(b);
		g[b].pb(a);
	}
	rep(i, 0, n) if (!disc[i]) dfs(i, -1);
	cout << ans;
}