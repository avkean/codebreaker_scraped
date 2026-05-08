#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp> 
using namespace __gnu_pbds;
using namespace std;
typedef tree<
	int,
	null_type,
	less_equal<int>,
	rb_tree_tag,
	tree_order_statistics_node_update>
o_set;

int n, q, a[200005], ans[200005];
pair<pair<int, int>, int> qu[200005];
vector<pair<int, int>> v;
o_set st;

int32_t main() {
	ios::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);
	cin >> n;
	for (int i = 1; i <= n; i++) {
		int x; cin >> x; a[i] = x;
		v.emplace_back(x, -i);
	}
	sort(v.begin(), v.end(), greater<pair<int, int>>());
	
	cin >> q;
	for (int i = 0; i < q; i++) {
		cin >> qu[i].first.first >> qu[i].first.second;
		qu[i].second = i;
	}
	
	sort(qu, qu + q);
	
	int j = 0;
	for (int k = 1; k <= n; k++) {
		st.insert(-v[k - 1].second);
		while (j < q && qu[j].first.first <= k) {
			ans[qu[j].second] = a[*st.find_by_order(qu[j].first.second - 1)];
			j++;
		}
	}
	
	for (int i = 0; i < q; i++) cout << ans[i] << '\n';
}
