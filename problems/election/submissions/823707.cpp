#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
#ifdef LOCAL
#include <debug.hpp>
#else
#define dbg(...) false
#endif

#pragma region
struct segtree{
	struct node{
		i64 v = -INT_MAX;

		void apply(int l, int r, i64 x){
			v = max(v, x);
		}
	};

	static node merge(const node &lhs, const node &rhs){
		return node{
			max(lhs.v, rhs.v)
		};
	}

	void push(int ti, int tl, int tr){
		int tm = (tl + tr) >> 1;
		int tz = ti + 2 * (tm - tl + 1);
		/*
		if (t[ti].d != 0){
			t[ti + 1].apply(tl, tm, t[ti].d);
			t[tz].apply(tm + 1, tr, t[ti].d);
			t[ti].d = 0;
		}
		*/
	}

	int n;
	vector<node> t;

	segtree() = default;

	segtree(int n) : n(n), t(n * 2 - 1){
		build(0, 0, n - 1);
	}

	template<class T>
	segtree(const vector<T> &v) : n(v.size()), t(n * 2 - 1){
		build(0, 0, n - 1, v);
	}


	void pull(int ti, int tz){
		t[ti] = merge(t[ti + 1], t[tz]);
	}

	template<class... A>
	void update(int l, int r, const A &...a) { update(0, 0, n - 1, l, r, a...); }


	node query(int p) { return query(0, 0, n - 1, p, p); }

	node query(int l, int r) { return query(0, 0, n - 1, l, r); }


private:
	void build(int ti, int tl, int tr){
		if (tl == tr){
			return;
		}
		int tm = (tl + tr) >> 1;
		int tz = ti + 2 * (tm - tl + 1);
		build(ti + 1, tl, tm);
		build(tz, tm + 1, tr);
		pull(ti, tz);
	}

	template<class T>
	void build(int ti, int tl, int tr, const vector<T> &v){
		if (tl == tr){
			t[ti].apply(tl, tr, v[tl]);
			return;
		}
		int tm = (tl + tr) >> 1;
		int tz = ti + 2 * (tm - tl + 1);
		build(ti + 1, tl, tm, v);
		build(tz, tm + 1, tr, v);
		pull(ti, tz);
	}

	template<class... A>
	void update(int ti, int tl, int tr, int l, int r, const A &...a){
		if (l <= tl && tr <= r){
			t[ti].apply(tl, tr, a...);
			return;
		}
		int tm = (tl + tr) >> 1;
		int tz = ti + 2 * (tm - tl + 1);
		push(ti, tl, tr);
		if (l <= tm){
			update(ti + 1, tl, tm, l, r, a...);
		}
		if (r > tm){
			update(tz, tm + 1, tr, l, r, a...);
		}
		pull(ti, tz);
	}

	node query(int ti, int tl, int tr, int l, int r){
		if (l <= tl && tr <= r){
			return t[ti];
		}
		int tm = (tl + tr) >> 1;
		int tz = ti + 2 * (tm - tl + 1);
		push(ti, tl, tr);
		node res;
		if (r <= tm){
			res = query(ti + 1, tl, tm, l, r);
		}
		else if (l > tm){
			res = query(tz, tm + 1, tr, l, r);
		}
		else{
			res = merge(query(ti + 1, tl, tm, l, r), query(tz, tm + 1, tr, l, r));
		}
		pull(ti, tz);
		return res;
	}
};
#pragma endregion


int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

	int n, l;
	cin >> n >> l;
	const int MAXN = 301020;
	string s;
	cin >> s;
	segtree st(MAXN * 2);
	st.update(MAXN, MAXN, 0);
	vector<i64> dp(n, -INT_MAX);
	vector<i64> pref(n + 1);
	pref[0] = 0;
	for (int i = 0; i < n; i++){
		pref[i + 1] = pref[i] + (s[i] == 'J' ? 1 : -1);
	}
	for (int i = l - 1; i < n; i++){
		dp[i] = max(st.query(0, MAXN + pref[i + 1] - 1).v + 1, st.query(MAXN + pref[i + 1], MAXN * 2 - 1).v - 1);
		st.update(MAXN + pref[i - l + 2], MAXN + pref[i - l + 2], dp[i - l + 1]);
	}
	cout << dp[n - 1] << '\n';
}
