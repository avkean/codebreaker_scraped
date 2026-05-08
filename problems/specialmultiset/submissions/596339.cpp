#include <bits/stdc++.h>
using namespace std;
const int MOD = 998'244'353;
struct seg {
	int n, h;
	vector<int> m, c, val;
	seg(int _n): n(_n), h(32-__builtin_clz(n)), m(n,1), c(n,0), val(2*n,0) {}
	void calc(int x, int k) {
		val[x] = (1LL * m[x] * (val[x<<1] + val[x<<1|1]) + 1LL * c[x] * k) % MOD;
	}
	void app(int x, int a, int b, int k) {
		// a(m[x]+c[x])+b
		val[x] = (1LL * a * val[x] + 1LL * b * k) % MOD;
		if(x < n) {
			m[x] = 1LL * m[x] * a % MOD;
			c[x] = (1LL * c[x] * a + b) % MOD;
		}
	}
	void build(int x) {
		int k = 2;
		for(x+=n;x>>=1;k<<=1)
			calc(x, k);
	}
	void push(int x) {
		int s = h, k = 1 << (h - 1);
		for(x+=n;s;--s,k>>=1) {
			int i = (x >> s);
			app(i<<1,m[i],c[i],k);
			app(i<<1|1,m[i],c[i],k);
			m[i]=1;
			c[i]=0;
		}
	}
	void up(int l, int r, int a, int b) {
		push(l);
		push(r-1);
		int l0=l, r0=r, k=1;
		for(l+=n,r+=n;l<r;l>>=1,r>>=1,k<<=1) {
			if(l&1) app(l++,a,b,k);
			if(r&1) app(--r,a,b,k);
		}
		build(l0);
		build(r0-1);
	}
	int qry(int l, int r) {
		push(l);
		push(r-1);
		int ans = 0;
		for(l+=n,r+=n;l<r;l>>=1,r>>=1) {
			if(l&1) (ans+=val[l++])%=MOD;
			if(r&1) (ans+=val[--r])%=MOD;
		}
		return ans;
	}
};
int main() {
	int n, q;
	cin >> n >> q;
	seg s(n);
	set<pair<int,int>> st[q];
	for(int i=0;i<q;i++) {
		st[i].insert({-1,0});
		st[i].insert({n,1});
	}
	for(int i=0;i<q;i++) {
		int t;
		cin >> t;
		if(t == 1) {
			int l, r, x;
			cin >> l >> r >> x;
			l--;
			x--;
			auto it = st[x].lower_bound({r,0});
			auto orig = (it->first==r?it:prev(it))->second;
			while(1) {
				auto prv = prev(it);
				if(prv->second)
					s.up(max(prv->first,l),min(it->first,r),2,0);
				else
					s.up(max(prv->first,l),min(it->first,r),1,1);
				if(it->first <= r)
					st[x].erase(it);
				it = prv;
				if(it->first < l)
					break;
			}
			st[x].insert({r,orig});
			st[x].insert({l,1});
		} else {
			int l, r;
			cin >> l >> r;
			cout << s.qry(l-1,r) << "\n";
		}
	}
}