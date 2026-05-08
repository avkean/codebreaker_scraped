#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
#ifdef LOCAL
#include <debug.hpp>
#else
#define dbg(...) false
#endif

struct node{
	int s, e, m;
	i64 v = 0, d = 0;
	int bit = 0;
	node *lhs, *rhs;
	node(int s, int e, int b) : s(s), e(e), m((s + e) >> 1), bit(b){
		if (s == e){
			return;
		}
		lhs = new node(s, m, b - 1);
		rhs = new node(m + 1, e, b - 1);
	}
	node(int n) : node(0, n - 1, 31 - __builtin_clz(n)){}

	void apply(i64 x){
		v += (e - s + 1) * x;
		d += x;
	}

	void pull(){
		v = lhs->v + rhs->v;
	}

	void push(){
		if (d != 0){
			lhs->apply(d);
			rhs->apply(d);
			d = 0;
		}
	}

	void update(int l, int r, int xf, i64 x){
		//dbg("update {} {} {} {}", l, r, s, e);
		if (l <= s && e <= r){
			apply(x);
			//dbg("applied {} {} {}", s, e, v);
			return;
		}
		push();
		if (l <= m){
			int ll = l;
			int lr = min(m, r);
			int MASK = 1 << bit;
			if ((1 << bit) & xf){
				MASK >>= 1;
				ll ^= MASK;
				lr ^= MASK;
				rhs->update(ll, lr, xf, x);
			}
			else{
				lhs->update(ll, lr, xf, x);
			}
		}
		if (r >= m + 1){
			int rl = max(l, m + 1);
			int rr = r;
			int MASK = 1 << bit;
			if ((1 << bit) & xf){
				MASK >>= 1;
				rl ^= MASK;
				rr ^= MASK;
				lhs->update(rl, rr, xf, x);
			}
			else{
				rhs->update(rl, rr, xf, x);
			}
		}
		pull();
	}

	i64 query(int l, int r, int xf){
		//dbg("query {} {} {} {}", l, r, xf, bitset<8>(1 << bit).to_string());
		if (l <= s && e <= r){
			return v;
		}
		push();
		i64 res = 0;
		if (l <= m){
			int ll = l;
			int lr = min(m, r);
			int MASK = 1 << bit;
			if ((1 << bit) & xf){
				//dbg("XOR!");
				MASK >>= 1;
				ll ^= MASK;
				lr ^= MASK;
				res += rhs->query(ll, lr, xf);
			}
			else{
				res += lhs->query(ll, lr, xf);
			}
		}
		if (r >= m + 1){
			int rl = max(l, m + 1);
			int rr = r;
			int MASK = 1 << bit;
			if ((1 << bit) & xf){
				//dbg("XOR!");
				MASK >>= 1;
				rl ^= MASK;
				rr ^= MASK;
				res += lhs->query(rl, rr, xf);
			}
			else{
				res += rhs->query(rl, rr, xf);
			}
		}
		pull();
		return res;
	}
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

	int n, q;
	cin >> n >> q;
	node *root = new node(1 << n);
	for (int t, l, r, x, v; q--;){
		cin >> t >> l >> r;
		if (t == 1){
			cin >> v >> x;
			x <<= 1;
			root->update(l, r, x, v);
		}
		else{
			cin >> x;
			x <<= 1;
			cout << root->query(l, r, x) << '\n';
		}
	}
}

