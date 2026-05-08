#include <bits/stdc++.h>
#include "holiday.h"
using namespace std;
typedef long long ll;
const int MAXN = 300000;
vector<ll> vals;
int lb = 0, rb = -1, stv, arr[MAXN];
ll opt[4][MAXN];
struct node{
	int s, e, m; ll sum, amt;
	node *l, *r;
	node (int _s, int _e){
		s = _s, e = _e, m = (s + e) >> 1, sum = amt = 0;
		if (s != e){
			l = new node(s, m); r = new node(m + 1, e);
		}
	}
	void update(int x, bool typ){
		if (typ){
			sum += vals[x]; amt++;
		}
		else{
			sum -= vals[x]; amt--;
		}
		if (s == e) return;
		else if (x <= m) l->update(x, typ);
		else r->update(x, typ);
	}
	ll query(ll v){
		if (v >= amt) return sum;
		if (s == e) return v * vals[s];
		if (v <= r->amt) return r->query(v);
		else return l->query(v - r->amt) + r->sum;
	}
}*root;
void dncl(int s, int e, int pl, int pr, int mult, int oid){
	if (s > e) return;
	int nd = (s + e) >> 1, rce = (mult == 1 ? stv : stv - 1);
	ll mv = -1; int mid;
	while (lb > pr){
		lb--; root->update(arr[lb], 1);
	}
	while (rb < rce){
		rb++; root->update(arr[rb], 1);
	}
	while (lb < pr){
		root->update(arr[lb], 0); lb++;
	}
	while (rb > rce){
		root->update(arr[rb], 0); rb--;
	}
	for (int i = pr; i >= pl; i--){
		ll dl = max(0, nd - mult * (stv - i)), res = root->query(dl);
		if (res > mv){
			mv = res; mid = i;
		}
		if (i != pl){
			lb--; root->update(arr[lb], 1);
		}
	}
	opt[oid][nd] = mv;
	dncl(s, nd - 1, mid, pr, mult, oid); dncl(nd + 1, e, pl, mid, mult, oid);
}
void dncr(int s, int e, int pl, int pr, int mult, int oid){
	if (s > e) return;
	int nd = (s + e) >> 1, lce = (mult == 1 ? stv : stv + 1);
	ll mv = -1; int mid;
	while (lb > lce){
		lb--; root->update(arr[lb], 1);
	}
	while (rb < pl){
		rb++; root->update(arr[rb], 1);
	}
	while (lb < lce){
		root->update(arr[lb], 0); lb++;
	}
	while (rb > pl){
		root->update(arr[rb], 0); rb--;
	}
	for (int i = pl; i <= pr; i++){
		ll dl = max(0, nd - mult * (i - stv)), res = root->query(dl);
		if (res > mv){
			mv = res; mid = i;
		}
		if (i != pr){
			rb++; root->update(arr[rb], 1);
		}
	}
	opt[oid][nd] = mv;
	dncr(s, nd - 1, pl, mid, mult, oid); dncr(nd + 1, e, mid, pr, mult, oid);
}
ll findMaxAttraction(int n, int start, int d, int attr[]) {
    for (int i = 0; i < n; i++) vals.push_back(attr[i]);
    sort(vals.begin(), vals.end());
    vals.resize(distance(vals.begin(), unique(vals.begin(), vals.end())));
    for (int i = 0; i < n; i++) arr[i] = lower_bound(vals.begin(), vals.end(), attr[i]) - vals.begin();
    root = new node(0, vals.size() - 1);
    stv = start;
    dncl(0, d, 0, stv, 1, 0); dncl(0, d, 0, stv, 2, 1);
    dncr(0, d, stv, n - 1, 1, 2); dncr(0, d, stv, n - 1, 2, 3);
    ll ans = 0;
    for (int i = 0; i < d; i++) ans = max(ans, max(opt[1][i] + opt[2][d - i], opt[3][i] + opt[0][d - i]));
    return ans;
}