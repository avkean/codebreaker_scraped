#include <bits/stdc++.h>
using namespace std;
struct dat {
	vector<pair<int,int>> pref, suff;
	int sz;
	long long ans;
	dat(int _x): pref({{_x,1}}), suff({{_x,1}}), sz(1), ans(_x!=1) {}
};
dat op(dat x, dat y) {
	if(x.sz == 0)
		return y;
	if(y.sz == 0)
		return x;
	dat z = dat(1);
	z.sz = x.sz + y.sz;
	z.ans = x.ans + y.ans;
	z.pref = x.pref;
	int xgcd = x.pref.back().first;
	for(auto [v, p]: y.pref) {
		v = __gcd(v, xgcd);
		if(v != z.pref.back().first)
			z.pref.push_back({v, p + x.sz});
	}
	z.suff = y.suff;
	int ygcd = y.suff.back().first;
	for(auto [v, p]: x.suff) {
		v = __gcd(v, ygcd);
		if(v != z.suff.back().first)
			z.suff.push_back({v, p + y.sz});
	}
	int pos = (int)y.pref.size() - 1;
	for(int i = -1; auto [v, p]: x.suff) {
		i++;
		int ndx = (i == (int)x.suff.size() - 1 ? x.sz + 1 : x.suff[i+1].second);
		while(pos>=0 && __gcd(y.pref[pos].first, v) == 1)
			pos--;
		int ndy = (pos == (int)y.pref.size() - 1 ? y.sz : y.pref[pos+1].second - 1);
		z.ans += 1LL * (ndx - p) * ndy;
	}
	return z;
}
dat e = dat(1);
struct seg {
	vector<dat> val;
	int n;
	seg(int _n): n(_n), val(2*_n,e) {}
	void set(int x, dat v) {
		for(val[x+=n]=v;x>>=1;)
			val[x]=op(val[x<<1],val[x<<1|1]);
	}
	dat qry(int l, int r) {
		dat lft = e, rgt = e;
		for(l+=n,r+=n;l<r;l>>=1,r>>=1) {
			if(l&1)
				lft=op(lft,val[l++]);
			if(r&1)
				rgt=op(val[--r],rgt);
		}
		return op(lft,rgt);
	}
};
int main() {
	e.sz = 0;
	int n, q;
	cin >> n >> q;
	seg s(n);
	for(int i=0;i<n;i++) {
		int a;
		cin >> a;
		s.set(i,dat(a));
	}
	while(q--) {
		int t;
		cin >> t;
		if(t == 1) {
			int x, v;
			cin >> x >> v;
			s.set(x-1,dat(v));
		} else {
			int l, r;
			cin >> l >> r;
			cout << s.qry(l-1,r).ans << "\n";
		}
	}
}
