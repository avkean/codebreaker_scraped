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
//using ll = long long;
using ld = long double;
using ii = pair<int, int>;
using iii = tuple<int, int, int>;
using iiii = tuple<int, int, int, int>;
template<class key, class value = null_type, class cmp = less<key> >
using ordered_set = tree<key, value, cmp, rb_tree_tag, tree_order_statistics_node_update>;

#ifdef _WIN32
#define getchar_unlocked _getchar_nolock
#endif
void read(int &v) {
    v = 0;
    char ch = getchar_unlocked();
    for (; ch < '0' || ch > '9'; ch = getchar_unlocked());
    for (; '0' <= ch && ch <= '9'; ch = getchar_unlocked())
        v = (v << 3) + (v << 1) + (ch & 15);
}

int S, G, D, TY[200005], L[200005], R[200005], T[200005], h[200005];
ii ft[800005];
vector<int> disc;
set<iii> segs;

inline int ls(int x) { return x & -x; }

int cnt(int p) {
	int r = 0;
	for (; p; p -= ls(p)) r += ft[p].first;
	return r;
}

int sum(int p) {
	int r = 0;
	for (; p; p -= ls(p)) r += ft[p].second;
	return r;
}

void upd(int p) {
	int v = p;
	assert(binary_search(disc.begin(), disc.end(), p));
	p = lower_bound(disc.begin(), disc.end(), p) - disc.begin() + 1;
	for (; p <= disc.size(); p += ls(p)) {
		ft[p].first++;
		ft[p].second += v;
	}
}

void dell(int p) {
	int v = p;
	assert(binary_search(disc.begin(), disc.end(), p));
	p = lower_bound(disc.begin(), disc.end(), p) - disc.begin() + 1;
	for (; p <= disc.size(); p += ls(p)) {
		ft[p].first--;
		ft[p].second -= v;
	}
}

main() {
	read(S);
	read(G);
	read(D);
	disc.pb(1);
	disc.pb(S);
	disc.pb(G);
	for (int i = 1; i <= D; i++) {
		read(TY[i]);
		if (TY[i] == 1) {
			read(L[i]);
			read(R[i]);
			disc.pb(L[i]);
			disc.pb(R[i]);
		} else if (TY[i] == 2) {
			read(L[i]);
			read(R[i]);
			read(T[i]);
			disc.pb(L[i]);
			disc.pb(R[i]);
			disc.pb(L[i] - 1);
			disc.pb(R[i] + 1);
		} else {
			read(h[i]);
			disc.pb(h[i]);
		}
	}
	sort(disc.begin(), disc.end());
	disc.erase(unique(disc.begin(), disc.end()), disc.end());
	upd(S);
	segs.emplace(1, S, 1);
	for (int i = 1, l, r, t, ql, qr, qG; i <= D; i++) {
		if (TY[i] == 1) {
			l = L[i];
			r = R[i];
			ql = lower_bound(disc.begin(), disc.end(), l) - disc.begin() + 1;
			qr = lower_bound(disc.begin(), disc.end(), r) - disc.begin() + 1;
			qG = lower_bound(disc.begin(), disc.end(), G) - disc.begin() + 1;
			int ret = llabs(l - G) + llabs(r - G) + r - l + r - l + 1;
			ret -= cnt(qr - 1) - cnt(ql - 1);
			ret += (2 * G - 1) * max(0ll, cnt(min(qr - 1, qG - 1)) - cnt(ql - 1)) - 2 * max(0ll, sum(min(qr - 1, qG - 1)) - sum(ql - 1));
			ret += (-2 * G + 1) * max(0ll, cnt(qr - 1) - cnt(max(ql - 1, qG - 1))) + 2 * max(0ll, sum(qr - 1) - sum(max(ql - 1, qG - 1)));
			printf("%lld\n", ret);
		} else if (TY[i] == 2) {
			l = L[i];
			r = R[i];
			t = T[i];
			vector<set<iii>::iterator> del;
			vector<iii> add;
			auto it = segs.upper_bound(mt(l, (int)1e9, (int)1e9));
			it--;
			del.pb(it);
			add.eb(g0(*it), l - 1, g2(*it));
			if (g1(*it) >= r) {
				add.eb(r + 1, g1(*it), g2(*it));
			} else {
				for (++it; it != segs.end() && r > g1(*it); ++it) del.pb(it);
				if (it != segs.end()) {
					del.pb(it);
					add.eb(r + 1, g1(*it), g2(*it));
				}
			}
			for (auto i : del) {
				dell(g1(*i));
				segs.erase(i);
			}
			add.eb(l, r, t);
			for (auto [l, r, t] : add) {
				if (l > r) continue;
				upd(r);
				segs.emplace(l, r, t);
			}
			int ll = l, rr = r;
			it = segs.find(mt(l, r, t));
			del.clear();
			del.pb(it);
			if (it != segs.begin()) {
				--it;
				if (g2(*it) == t) {
					del.pb(it);
					ll = g0(*it);
				}
				++it;
			}
			if (it != segs.end()) {
				++it;
				if (g2(*it) == t) {
					del.pb(it);
					rr = g1(*it);
				}
				--it;
			}
			for (auto i : del) {
				dell(g1(*i));
				segs.erase(i);
			}
			upd(rr);
			segs.emplace(ll, rr, t);
		} else {
			G = h[i];
		}
	}
}