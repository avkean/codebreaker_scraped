#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MAXN = 200005;
int nums; ll ppl;
int sd[MAXN];
ll pa[MAXN], pai[MAXN], dp[MAXN], ans[MAXN];
ll asum(int l, int r){
	return pa[r] - pa[l - 1];
};
ll aisum(int l, int r){
	return pai[r] - pai[l - 1];
}
ll cost(int x, int dist){ // dist represents distance to safety
	if (sd[x] == -1) return 0;
	dist = min(dist, sd[x] + 1);
	int l = x - dist + 1, r = x + dist - 1;
	return x * asum(l, x) - aisum(l, x) + aisum(x, r) - x * asum(x, r) + dist * (ppl - asum(l, r));
}
ll lcost(int l, int x){
	return cost(x, x - l + 1);
}
ll rcost(int r, int x){
	return cost(x, r - x + 1);
}
void dnc(int s, int e, int l, int r, bool type, vector<pair<int, int>> &posv){
	if (s > e) return;
	int m = (s + e) >> 1, pos = posv[m].first, qind = posv[m].second;
	ll mv = -1; int mind;
	if (type){
		for (int i = max(pos, l); i <= r; i++){
			ll v = lcost(pos, i);
			if (v > mv) mv = v, mind = i;
		}
	}
	else{
		for (int i = l; i <= min(pos, r); i++){
			ll v = rcost(pos, i);
			if (v > mv) mv = v, mind = i;
		}
	}
	ans[qind] = max(ans[qind], mv);
	dnc(s, m - 1, l, mind, type, posv); dnc(m + 1, e, mind, r, type, posv);
}
struct node{
	int s, e, m; vector<pair<int, int>> qv;
	node *l, *r;
	node (int _s, int _e){
		s = _s, e = _e, m = (s + e) >> 1;
		if (s != e){
			l = new node(s, m);
			r = new node(m + 1, e);
		}
	}
	void update(int x, int y, pair<int, int> q){
		if (x > y) return;
		if (x == s && y == e) {
			qv.push_back(q);
			return;
		}
		else if (y <= m) l->update(x, y, q);
		else if (x > m) r->update(x, y, q);
		else{
			l->update(x, m, q);
			r->update(m + 1, y, q);
		}
	}
	void calc(bool type){
		sort(qv.begin(), qv.end());
		dnc(0, qv.size() - 1, s, e, type, qv);
		if (s != e){
			l->calc(type); r->calc(type);
		}
	}
};
int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	cin >> nums >> ppl;
	for (int i = 1; i <= nums; i++){
		ll a; cin >> a;
		pa[i] = pa[i - 1] + a;
		pai[i] = pai[i - 1] + a * i;
	}
	for (int i = 1; i <= nums; i++){
		int lo = 0, hi = min(i - 1, nums - i), ans = -1;
		while (lo <= hi){
			int dist = (lo + hi) >> 1;
			if (asum(i - dist, i + dist) <= ppl){
				ans = dist;
				lo = dist + 1;
			}
			else hi = dist - 1;
		}
		sd[i] = ans;
	}
	int queries; cin >> queries;
	node *rootl = new node(1, nums), *rootr = new node(1, nums);
	for (int q = 0; q < queries; q++){
		int l, r, m; cin >> l >> r; 
		m = (l + r) >> 1;
		rootl->update(l, m, {l, q}); rootr->update(m + 1, r, {r, q});
	}
	rootl->calc(1); rootr->calc(0);
	for (int q = 0; q < queries; q++) cout << ans[q] << '\n';
}