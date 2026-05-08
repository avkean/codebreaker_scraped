#include <bits/stdc++.h>
#include "askonegetonefree.h"
using namespace std;

typedef long long ll;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef deque<int> dqi;
typedef pair<ll, ll> pll;

#define ppf pop_front
#define pf push_front
#define pb push_back
#define fr first
#define sc second
#define all(a) a.begin(), a.end()
#define sr(a) sort(all(a))
#define sz(a) a.size()
#define rep(x, a, b) for(auto x=a;(a<b?x<b:x>b);(a<b?x++:x--))
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)

const int MAXN = 1e4+5;
ll ans[MAXN], lg[MAXN], idx[MAXN];
Answer x, res;

bool c(ll mid, ll pq) {
	x = query(mid);
	if (pq) swap(x.p, x.q);
	return(x.p);
}

ll bsta(ll l, ll r, ll pq) {
	while (l + 1 < r) {
		ll mid = l + ((r-l)>>1);
		if (c(mid, pq)) l = mid;
		else r = mid;
	}
	return l;
}

Answer guess(int n) {
	rep(i, 2, n+2) lg[i] = ceil(log2(i));
	rep(i, 2, n+1) {
		ll mx = 1e9;
		rep(j, 2, i+1) {
			ll mx1 = max(ans[j-1], ans[i-j+1]) + 1;
			mxto(mx1, lg[j-1] + lg[i-j+1] + 1);
			if (mx1 < mx) {
				mx = mx1;
				idx[i] = j;
			}
		}
		ans[i] = mx;
	}
	ll l = 0, r = n;
	while (l + 1 < r) {
		ll a1 = l + idx[r-l] - 1;
		x = query(a1);
		if (x.p == x.q) {
			if (!x.p) r = a1;
			else l = a1;
		} else {
			if (!x.p) {
				res.p = bsta(l, a1, 0);
				res.q = bsta(a1, r, 1);
			} else {
				res.p = bsta(a1, r, 0);
				res.q = bsta(l, a1, 1);
			}
			return res;
		}
	}
	res.p = res.q = l;
	return res;
}