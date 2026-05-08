#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 2e9 + 7;
struct node{
	int s, e, m, val;
	node *l, *r;
	node(int _s, int _e){
		s = _s, e = _e, m = (s + e) >> 1, val = inf;
		if (s != e){
			l = new node(s, m);
			r = new node(m + 1, e);
		}
	}
	void update(int p, int v){
		if (s == e){
			val = min(val, v);
			return;
		}
		else if (p <= m) l->update(p, v);
		else r->update(p, v);
		val = min(l->val, r->val);
	}
	int query(int x, int y, int v){
		if (x == s && y == e){
			if (val > v) return -1;
			if (s == e) return s;
			if (l->val <= v) return l->query(s, m, v);
			return r->query(m + 1, e, v);
		}
		else if (y <= m) return l->query(x, y, v);
		else if (x > m) return r->query(x, y, v);
		else{
			int lqry = l->query(x, m, v);
			if (lqry != -1) return lqry;
			return r->query(m + 1, y, v);
		}
	}
	void clear(){
		val = inf;
		if (s != e){
			l->clear();
			r->clear();
		}
	}
};
int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	int nums, range; cin >> nums >> range;
	vector<tuple<int, int, int>> vec(nums);
	vector<int> disc;
	disc.push_back(1); disc.push_back(range + 1);
	for (int i = 0; i < nums; i++){
		int l, r, v; cin >> l >> r >> v;
		vec[i] = make_tuple(l, r, v);
		disc.push_back(l); disc.push_back(r + 1);
	}
	sort(disc.begin(), disc.end());
	disc.resize(distance(disc.begin(), unique(disc.begin(), disc.end())));
	for (int i = 0; i < nums; i++){
		int l, r, v; tie(l, r, v) = vec[i];
		vec[i] = make_tuple(lower_bound(disc.begin(), disc.end(), l) - disc.begin(), upper_bound(disc.begin(), disc.end(), r) - disc.begin() - 1, v);
	}
	sort(vec.begin(), vec.end());
	node *root = new node(0, disc.size() - 2);
	ll l = 0, r = 2e9, ans = -1;
	while (l <= r){
		ll mxsum = (l + r) >> 1;
		set<int> rpts;
		priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> upd;
		root->clear();
		rpts.insert(-1);
		for (int i = 0; i < nums; i++){
			int li, ri, v; tie(li, ri, v) = vec[i];
			if (v > mxsum) continue;
			if (rpts.count(li - 1)){
				root->update(ri, v);
				rpts.insert(ri);
				continue;
			}
			while (!upd.empty() && upd.top().first < li){
				int ind = upd.top().second; upd.pop();
				root->update(get<1>(vec[ind]), get<2>(vec[ind]));
			}
			int pos = root->query(li, ri, mxsum - v);
			if (pos != -1){
				rpts.insert(ri);
				upd.push({pos, i});
			}
		}
		if (rpts.count(disc.size() - 2)){
			ans = mxsum;
			r = mxsum - 1;
		}
		else l = mxsum + 1;
	}
	cout << ans;
}
