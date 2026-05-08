#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
#ifdef _WIN32
#define getchar_unlocked _getchar_nolock
#endif
#define int long long
#define mp make_pair
#define mt make_tuple
#define pb push_back
#define ppb pop_back
#define eb emplace_back
#define g0(a) get<0>(a)
#define g1(a) get<1>(a)
#define g2(a) get<2>(a)
#define g3(a) get<3>(a)
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
using db = double;
using ll = long long;
using ld = long double;
using ii = pair<int, int>;
using iii = tuple<int, int, int>;
using iiii = tuple<int, int, int, int>;
template<class key, class value = null_type, class cmp = less<key> >
using ordered_set = tree<key, value, cmp, rb_tree_tag, tree_order_statistics_node_update>;

int N, a, b, d, ans, X[100005], Y[100005], cnt[100005];
set<ii> hor[200005], ver[200005];
vector<int> disc, _hor[200005], _ver[200005];
map<int, int> conv;

void remove(int n) {
	hor[conv[Y[n]]].erase(mp(X[n], n));
	ver[conv[X[n]]].erase(mp(Y[n], n));
}

vector<int> getall(int n) {
	int t1 = conv[Y[n] + d], t2 = conv[Y[n] - d], t3 = conv[X[n] + d], t4 = conv[X[n] - d];
	vector<int> ret;
	// top row, excluding top-right
	for (auto it = hor[t1].lower_bound(mp(X[n] - d, -1ll)); it != hor[t1].end() && it->first < X[n] + d; ++it) ret.pb(it->second);
	// right column, excluding bottom-right
	for (auto it = ver[t3].upper_bound(mp(Y[n] - d, (int)1e9)); it != ver[t3].end() && it->first <= Y[n] + d; ++it) ret.pb(it->second);
	// bottom row, excluding bottom-left
	for (auto it = hor[t2].upper_bound(mp(X[n] - d, (int)1e9)); it != hor[t2].end() && it->first <= X[n] + d; ++it) ret.pb(it->second);
	// left column, excluding top-left
	for (auto it = ver[t4].lower_bound(mp(Y[n] - d, -1ll)); it != ver[t4].end() && it->first < Y[n] + d; ++it) ret.pb(it->second);
	for (auto i : ret) remove(i);
	return ret;
}

int _cnt(int n) {
	int t1 = conv[Y[n] + d], t2 = conv[Y[n] - d], t3 = conv[X[n] + d], t4 = conv[X[n] - d], ret = 0;
	// top row, excluding top-right
	auto it = lower_bound(_hor[t1].begin(), _hor[t1].end(), X[n] - d);
	auto it2 = lower_bound(_hor[t1].begin(), _hor[t1].end(), X[n] + d);
	ret += it2 - it;
	// right column, excluding bottom-right
	it = upper_bound(_ver[t3].begin(), _ver[t3].end(), Y[n] - d);
	it2 = upper_bound(_ver[t3].begin(), _ver[t3].end(), Y[n] + d);
	ret += it2 - it;
	// bottom row, excluding bottom-left
	it = upper_bound(_hor[t2].begin(), _hor[t2].end(), X[n] - d);
	it2 = upper_bound(_hor[t2].begin(), _hor[t2].end(), X[n] + d);
	ret += it2 - it;
	// left column, excluding top-left
	it = lower_bound(_ver[t4].begin(), _ver[t4].end(), Y[n] - d);
	it2 = lower_bound(_ver[t4].begin(), _ver[t4].end(), Y[n] + d);
	ret += it2 - it;
	return ret;
}

void dfs(int n) {
	ans += cnt[n];
	for (auto u : getall(n)) dfs(u);
}

main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> N >> a >> b;
	for (int i = 1, _X, _Y; i <= N; i++) {
		cin >> _X >> _Y;
		X[i] = _X + _Y;
		Y[i] = _X - _Y;
		disc.pb(X[i]);
		disc.pb(Y[i]);
	}
	sort(disc.begin(), disc.end());
	disc.erase(unique(disc.begin(), disc.end()), disc.end());
	for (int i = 0; i < disc.size(); i++) conv[disc[i]] = i + 1;
	for (int i = 1; i <= N; i++) {
		hor[conv[Y[i]]].emplace(X[i], i);
		ver[conv[X[i]]].emplace(Y[i], i);
		_hor[conv[Y[i]]].eb(X[i]);
		_ver[conv[X[i]]].eb(Y[i]);
	}
	for (int i = 1; i <= disc.size(); i++) {
		sort(_hor[i].begin(), _hor[i].end());
		sort(_ver[i].begin(), _ver[i].end());
	}
	d = max(llabs(X[a] - X[b]), llabs(Y[a] - Y[b]));
	for (int i = 1; i <= N; i++) cnt[i] = _cnt(i);
	remove(a);
	dfs(a);
	cout << ans / 2 << '\n';
}