#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;
typedef pair<ll, ll> pl;
typedef tuple<ll, ll, ll> tl;
typedef tuple<ll, ll, ll, ll> ql;

const ll INF = 1000000000000000000ll;
const ll MOD = 1000000007ll;

ll N, X[100005], Y[100005], P[100005];
vector <ql> red, blue;
ll qidx = 0;

struct Node {
	
	ll s, e, m, value, cover;
	Node *left, *right;
	
	Node(ll _s, ll _e) {
		s = _s;
		e = _e;
		m = s + (e - s) / 2;
		value = 0;
		cover = 0;
		left = nullptr;
		right = nullptr;
	}
	
	~Node() {
		if (left != nullptr) {
			delete left;
			delete right;
		}
	}
	
	void build() {
		left = new Node(s, m);
		right = new Node(m + 1, e);
	}
	
	void update(ll l, ll r, ll v) {
		//cout << "qidx = " << ++qidx << ", Node (" << s << ", " << e << ") called update(" << l << ", " << r << ", " << v << ")\n";
		if (r < s || e < l) return;
		if (l <= s && e <= r) cover += v;
		else {
			if (left == nullptr) build();
			left->update(l, r, v);
			right->update(l, r, v);
		}
		if (cover == 0 && left == nullptr) value = 0;
		else if (cover == 0) value = left->value + right->value;
		else value = e - s + 1;
	}
	
	ll query() {
		return value;
	}
	
} *root;

ll solve(vector <ql> &v) {
	
	/*
	cout << "List of rectangles:\n";
	for (ql rect : v) {
		cout << get<0>(rect) << " " << get<1>(rect) << " " << get<2>(rect) << " " << get<3>(rect) << "\n";
	}
	*/
	
	vector <ql> events;
	
	for (ql rect : v) {
		events.emplace_back(get<0>(rect), 1, get<2>(rect), get<3>(rect));
		events.emplace_back(get<1>(rect) + 1, -1, get<2>(rect), get<3>(rect));
	}
	
	sort(events.begin(), events.end());
	
	root = new Node(-400000000, 400000000);
	ll x = get<0>(events[0]);
	ll ans = 0;
	
	for (ql event : events) {
		ans += root->query() * (get<0>(event) - x);
		x = get<0>(event);
		root->update(get<2>(event), get<3>(event), get<1>(event));
	}
	
	delete root;
	
	//cout << "answer: " << ans << "\n";
	return ans;
}

int main() {
	
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	
	cin >> N;
	
	for (ll i = 1; i <= N; i++) {
		
		cin >> X[i] >> Y[i] >> P[i];
		
		ll sq_type, sq_left, sq_right, sq_bottom, sq_top;
		
		// outer square
		sq_type = ((X[i] + Y[i] + P[i]) % 2) ? 1 : 0;
		sq_left = (X[i] + Y[i] - P[i] + sq_type) / 2;
		sq_right = (X[i] + Y[i] + P[i] + sq_type) / 2;
		sq_bottom = (X[i] - Y[i] - P[i] + sq_type) / 2;
		sq_top = (X[i] - Y[i] + P[i] + sq_type) / 2;
		if (sq_type == 0) red.emplace_back(sq_left, sq_right, sq_bottom, sq_top);
		else blue.emplace_back(sq_left, sq_right, sq_bottom, sq_top);
		
		// inner square
		if (P[i] > 0) {
			sq_type = ((X[i] + Y[i] + (P[i] - 1)) % 2) ? 1 : 0;
			sq_left = (X[i] + Y[i] - (P[i] - 1) + sq_type) / 2;
			sq_right = (X[i] + Y[i] + (P[i] - 1) + sq_type) / 2;
			sq_bottom = (X[i] - Y[i] - (P[i] - 1) + sq_type) / 2;
			sq_top = (X[i] - Y[i] + (P[i] - 1) + sq_type) / 2;
			if (sq_type == 0) red.emplace_back(sq_left, sq_right, sq_bottom, sq_top);
			else blue.emplace_back(sq_left, sq_right, sq_bottom, sq_top);
		}
		
	}
	
	cout << solve(red) + solve(blue) << "\n";
	
	return 0;
}











