#include "bits/stdc++.h"
#include <ext/pb_ds/assoc_container.hpp>
using namespace std;
using namespace __gnu_pbds;
using ll = long long;
using ld = long double;
using ull = unsigned long long;

template<class Key, class Compare = less<Key>>
using indexed_set = tree<Key, null_type, Compare, rb_tree_tag, tree_order_statistics_node_update>;

template<class Key, class Value, class Compare = less<Key>>
using indexed_map = tree<Key, Value, Compare, rb_tree_tag, tree_order_statistics_node_update>;

template<class Key>
using hash_set = gp_hash_table<
    Key, null_type, hash<Key>, equal_to<Key>, direct_mask_range_hashing<Key>, linear_probe_fn<>,
    hash_standard_resize_policy<hash_exponential_size_policy<>, hash_load_check_resize_trigger<true>, true>>;
    
template<class Key, class Value>
using hash_map = gp_hash_table<
    Key, Value, hash<Key>, equal_to<Key>, direct_mask_range_hashing<Key>, linear_probe_fn<>,
    hash_standard_resize_policy<hash_exponential_size_policy<>, hash_load_check_resize_trigger<true>, true>>;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

// https://codeforces.com/blog/entry/79148
class Timer: chrono::high_resolution_clock {
    const time_point start_time;
public:
    Timer(): start_time(now()) {}
    rep elapsed_time() const {
		return chrono::duration_cast<chrono::milliseconds>(now() - start_time).count();
	}
} timer;

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	int n, m;
	cin >> n >> m;
	priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq1, pq2;
	vector<ll> val1(n), val2(n);
	vector<bool> used(n, 0);
	ll tot = 0;
	for (int i = 0; i < n; i++) {
		cin >> val1[i] >> val2[i];
		tot += val1[i] + val2[i];
	}
	if (m == 2 * n) {
		cout << tot;
		return 0;
	}
	int cur = 0;
	ll ans = 0;
	vector<ll> pf = val1, sf = val1, pf_pos(n), sf_pos(n);
	sf_pos[n - 1] = n - 1;
	for (int i = 1; i < n; i++) {
		if (val1[i] < pf[i - 1]) {
			pf_pos[i] = i;
			pf[i] = val1[i];
		}
		else {
			pf_pos[i] = pf_pos[i - 1];
			pf[i] = pf[i - 1];
		}
	}
	for (int i = n - 2; i >= 0; i--) {
		if (val1[i] < sf[i + 1]) {
			sf_pos[i] = i;
			sf[i] = val1[i];
		}
		else {
			sf_pos[i] = sf_pos[i + 1];
			sf[i] = sf[i + 1];
		}
	}
	int pos1 = -1, pos2 = -1, pos3 = -1;
	if ((m & 1) && m >= 3) {
		ll res = 1e18;
		for (int i = 0; i < n; i++) {
			ll d = val1[i] + val2[i] + min(i ? pf[i - 1] : ll(1e18), i < n - 1 ? sf[i + 1] : ll(1e18));
			if (d < res) {
				res = d;
				pos2 = i;
				if (!i) {
					pos1 = sf_pos[i + 1];
				}
				else if (i == n - 1) {
					pos1 = pf_pos[i - 1];
				}
				else {
					if (pf[i - 1] < sf[i + 1]) {
						pos1 = pf_pos[i - 1];
					}
					else {
						pos1 = sf_pos[i + 1];
					}
				}
			}
		}
		if (n > 2) {
			vector<pair<ll, int>> b(n);
			for (int i = 0; i < n; i++) {
				b[i] = {val1[i], i};
			}
			sort(b.begin(), b.end());
			if (b[0].first + b[1].first + b[2].first < res) {
				res = b[0].first + b[1].first + b[2].first;
				pos1 = b[0].second;
				pos2 = b[1].second;
				pos3 = b[2].second;
			}
		}
		cur += 3;
		ans += res;
		if (pos3 != -1) {
			used[pos1] = used[pos2] = used[pos3] = 1;
		}
		else {
			used[pos1] = used[pos2] = 1;
		}
	}
	for (int i = 0; i < n; i++) {
		if (i != pos1 && i != pos2 && i != pos3) {
			pq1.push({val1[i], i});
			pq2.push({val1[i] + val2[i], i});
		}
		else if (pos3 != -1) {
			pq1.push({val2[i], -1});
		}
		else if (i == pos1) {
			pq1.push({val2[i], -1});
		}
	}
	while (true) {
		while (pq1.size() && pq1.top().second != -1 && used[pq1.top().second]) {
			pq1.pop();
		}
		while (pq2.size() && used[pq2.top().second]) {
			pq2.pop();
		}
		if (cur == m) {
			break;
		}
		if (cur == m - 1) {
			ans += pq1.top().first;
			break;
		}
		if (pq1.size() < 2) {
			ans += pq2.top().first;
			break;
		}
		pair<ll, int> a = pq1.top();
		pq1.pop();
		while (pq1.size() && pq1.top().second != -1 && used[pq1.top().second]) {
			pq1.pop();
		}
		if (!pq1.size()) {
			break;
		}
		if (pq2.empty() || a.first + pq1.top().first < pq2.top().first) {
			ans += a.first + pq1.top().first;
			int p = pq1.top().second;
			pq1.pop();
			if (p != -1) {
				used[p] = 1;
				pq1.push({val2[p], -1});
			}
			if (a.second != -1) {
				used[a.second] = 1;
				pq1.push({val2[a.second], -1});
			}
		}
		else {
			pq1.push(a);
			ans += pq2.top().first;
			used[pq2.top().second] = 1;
			pq2.pop();
		}
		cur += 2;
	}
	cout << ans;
	
	return 0;
}
