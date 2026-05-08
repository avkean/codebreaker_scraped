#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MAXN = 500005;
ll av[MAXN], bv[MAXN], cv[MAXN];
struct vals{
	ll a, b, c;
	ll eval(ll x){
		if (x < a) return -1;
		else if (x <= b) return c;
		else return c + x - b;
	}
};
vals join(vals l, vals r){
	vals ret;
	if (l.c > r.b) ret = {l.a, l.b, r.c + l.c - r.b};
	else if (l.c >= r.a) ret = {l.a, r.b + l.b - l.c, r.c};
	else ret = {r.a + l.b - l.c, r.b + l.b - l.c, r.c};
	return ret;
}
struct node{
	int s, e, m; vals v;
	node *l, *r;
	node (int _s, int _e){
		s = _s, e = _e, m = (s + e) >> 1;
		if (s == e) v = {av[s], bv[s], cv[s]};
		else{
			l = new node(s, m);
			r = new node(m + 1, e);
			v = join(l->v, r->v);
		}
	}
	void update(int p){
		if (s == e) {
			v = {av[s], bv[s], cv[s]};
			return;
		}
		else if (p <= m) l->update(p);
		else r->update(p);
		v = join(l->v, r->v);
	}
	pair<int, ll> query(int p, ll x){
		if (s == e){
			ll fx = v.eval(x);
			return (fx == -1 ? make_pair(-1, -1ll) : make_pair(s, fx));
		}
		if (p <= s && v.eval(x) != -1) return {e, v.eval(x)};
		if (p > m) return r->query(p, x);
		else{
			auto res = l->query(p, x);
			if (res.first == m){
				auto res2 = r->query(p, res.second);
				return (res2.second != -1 ? res2 : res);
			}
			else return res;
		}
	}
};
int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	int nums, queries; cin >> nums >> queries;
	for (int i = 1; i <= nums; i++) cin >> av[i] >> bv[i] >> cv[i];
	node *root = new node(1, nums);
	while (queries--){
		int op, p; cin >> op >> p;
		if (op == 1){
			cin >> av[p] >> bv[p] >> cv[p];
			root->update(p);
		}
		else{
			ll x; cin >> x;
			auto res = root->query(p, x);
			if (res.first == -1) cout << -1;
			else cout << res.first << ' ' << res.second;
			cout << '\n';
		}
	}
}