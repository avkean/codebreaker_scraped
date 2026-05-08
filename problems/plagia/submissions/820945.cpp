#pragma GCC optimize("O3,inline,unroll-loops,inline-functions,inline-small-functions,inline-functions-called-once")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <bits/stdc++.h>

using namespace std;
using i64 = int64_t;
using u64 = uint64_t;

struct Node {
	Node *left, *right;
	int l, r;
	int values[32];
	int lazy;

	Node(int a, int b) {
		l = a, r = b;
		lazy = 0;

		if (l == r) {
			int x;
			cin >> x;
			for (int i = 0; i < 32; ++i) values[i] = (x >> i) & 1;
		}
		else {
			int m = (l + r) >> 1;
			left = new Node(l, m);
			right = new Node(m + 1, r);
			for (int i = 0; i < 32; ++i) values[i] = left->values[i] + right->values[i];
		}
	}

	void prop() {
		left->lazy ^= lazy;
		right->lazy ^= lazy;
		while (lazy) {
			int i = __builtin_ctz(lazy);
			left->values[i] = left->r - left->l + 1 - left->values[i];
			right->values[i] = right->r - right->l + 1 - right->values[i];
			lazy &= lazy - 1;
		}
	}

	void update(int s, int e, int v) {
		if (s <= l && r <= e) {
			lazy ^= v;

			while (v) {
				int i = __builtin_ctz(v);
				values[i] = r - l + 1 - values[i];
				v &= v - 1;
			}
			return;
		}
		prop();
		if (e >= right->l) right->update(s, e, v);
		if (s <= left->r) left->update(s, e, v);
		
		for (int i = 0; i < 32; ++i) values[i] = left->values[i] + right->values[i];
	}

	i64 rsq(int s, int e) {

		if (s <= l && r <= e) {
			i64 ans = 0;
			for (int i = 0; i < 32; ++i) {
				ans += i64(values[i]) << i;
			}
			return ans;
		}

		prop();
		i64 ans = 0;
		
		if (e >= right->l) ans = right->rsq(s, e);
		if (s <= left->r) ans += left->rsq(s, e);
		
		return ans;
	}
};

Node *root;

int N, M;
int main() {
	ios_base::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);

	cin >> N >> M;

	root = new Node(0, N - 1);

	while (M--) {
		int T;
		cin >> T;
		if (T == 0) {
			int u, v;
			cin >> u >> v;
			cout << root->rsq(u, v) << '\n';
		}
		else {
			int x, y, z;
			cin >> x >> y >> z;
			root->update(x, y, z);
		}
	}
}
