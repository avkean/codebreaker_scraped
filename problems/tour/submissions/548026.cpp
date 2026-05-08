#include <bits//stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
typedef tree<long long, null_type, less<long long>, rb_tree_tag,
             tree_order_statistics_node_update>
    ordered_set;
typedef tree<long long, null_type, less_equal<long long>, rb_tree_tag,
             tree_order_statistics_node_update>
    ordered_multiset;
#define ll long long
#define ld long double
#define iloop(m, h) for (ll i = m; i != h; i += (m < h ? 1 : -1))
#define jloop(m, h) for (auto j = m; j != h; j += (m < h ? 1 : -1))
#define kloop(m, h) for (auto k = m; k != h; k += (m < h ? 1 : -1))
#define lloop(m, h) for (auto l = m; l != h; l += (m < h ? 1 : -1))
#define iloop_(m, h, g) for (auto i = m; i != h; i += g)
#define jloop_(m, h, g) for (auto j = m; j != h; j += g)
#define kloop_(m, h, g) for (auto k = m; k != h; k += g)
#define lloop_(m, h, g) for (auto l = m; l != h; l += g)
#define getchar_unlocked _getchar_nolock // comment before submission
#define pll pair<ll, ll>
#define plll pair<ll, pll>
#define pllll pair<pll, pll>
#define vll vector<ll>
#define qll queue<ll>
#define dll deque<ll>
#define pqll priority_queue<ll>
#define gll greater<ll>
#define INF 1000000000000000
#define MOD1 1000000007
#define MOD2 998244353
#define MOD3 1000000009
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	ll n, m;
	cin >> n >> m;
	char a[n][m];
	vector<pll> sp;
	pll c;
	iloop(0, n) jloop(0, m) {
		cin >> a[i][j];
		if ('0' <= a[i][j] && '9' >= a[i][j]) sp.push_back({i, j});
		if (a[i][j] == 'C') {c = {i, j};}
	}
	sp.push_back(c);
	vector<vector<vector<ll>>> dist;
	for (auto it : sp) {
		dist.push_back(vector<vector<ll>>());
		iloop(0, n) {
			dist.back().push_back(vector<ll>());
			jloop(0, m) {
				dist.back().back().push_back(INF);
			}
		}
		dist.back()[it.first][it.second] = 0;
		queue<pll> q;
		q.push(it);
		while (q.size()) {
			pll tmp = q.front();
			q.pop();
			if (tmp.first != 0 && a[tmp.first-1][tmp.second] != '~' && dist.back()[tmp.first-1][tmp.second] == INF) {
				dist.back()[tmp.first-1][tmp.second] = dist.back()[tmp.first][tmp.second] + 1;
				q.push({tmp.first-1, tmp.second});
			}
			if (tmp.first != n-1 && a[tmp.first+1][tmp.second] != '~' && dist.back()[tmp.first+1][tmp.second] == INF) {
				dist.back()[tmp.first+1][tmp.second] = dist.back()[tmp.first][tmp.second] + 1;
				q.push({tmp.first+1, tmp.second});
			}
			if (tmp.second != 0 && a[tmp.first][tmp.second-1] != '~' && dist.back()[tmp.first][tmp.second-1] == INF) {
				dist.back()[tmp.first][tmp.second-1] = dist.back()[tmp.first][tmp.second] + 1;
				q.push({tmp.first, tmp.second-1});
			}
			if (tmp.second != m-1 && a[tmp.first][tmp.second+1] != '~' && dist.back()[tmp.first][tmp.second+1] == INF) {
				dist.back()[tmp.first][tmp.second+1] = dist.back()[tmp.first][tmp.second] + 1;
				q.push({tmp.first, tmp.second+1});
			}
		}
	}
	ll st = sp.size();
	ll ndist[st][1<<st];
	iloop(0, st) jloop(0, 1<<st) ndist[i][j] = INF;
	priority_queue<pair<ll, pll>, vector<pair<ll, pll>>, greater<pair<ll, pll>>> pq;
	pq.push({0, {st-1, 0}});
	ndist[st-1][1<<(st-1)] = 0;
	while (pq.size()) {
		auto nd = pq.top();
		//cout << nd.first << ":" << nd.second.first << "," << nd.second.second << endl;
		pq.pop();
		if (ndist[nd.second.first][nd.second.second] < nd.first) continue;
		iloop(0, st) {
			if (nd.second.second&(1<<i)) continue;
			if (ndist[i][nd.second.second^(1<<i)] > nd.first + dist[nd.second.first][sp[i].first][sp[i].second]) {
				ndist[i][nd.second.second^(1<<i)] = nd.first + dist[nd.second.first][sp[i].first][sp[i].second];
				pq.push({ndist[i][nd.second.second^(1<<i)], {i, nd.second.second^(1<<i)}});
			}
		}
	}
	ll cans = 0;
	iloop(1<<(st-1), 1<<st) {
		ll tmp = 0;
		jloop(0, st-1) if (i&(1<<j)) tmp += a[sp[j].first][sp[j].second] - '0';
		cans = max(cans, tmp - 2 * ndist[st-1][i]);
	}
	cout << cans;
}

