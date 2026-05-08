#include <bits/stdc++.h>
/*
source: Modified from CF Blog Entry 18051, ACL library
date: 12 March 2025
status: tested on cokemoresugar and shamelessad4 (commutative op & app)
gohcart2 (non-commutative op, commutative app)
*/
#include <vector>
namespace bribritt {
template<class dat, dat (*op)(dat, dat), dat (*e)(), class lazyT, dat (*app)(dat, lazyT), lazyT (*comb)(lazyT, lazyT), lazyT (*id)()>
struct lazyseg {
	private:
		int n, h;
		std::vector<dat> seg;
		std::vector<lazyT> lazy;
		void calc(int x) {seg[x] = app(op(seg[x<<1],seg[x<<1|1]),lazy[x]);}
		void apply(int x, lazyT v) {
			seg[x] = app(seg[x], v);
			if(x < n)
				lazy[x] = comb(lazy[x], v);
		}
		void build(int x) {
			for(x+=n;x>>=1;)
				calc(x);
		}
		void push(int x) {
			int s = h;
			for(x += n; s; s--) {
				int i = x >> s;
				apply(i<<1,lazy[i]);
				apply(i<<1|1,lazy[i]);
				lazy[i] = id();
			}
		}
	public:
		lazyseg(int _n): n(_n), h(32-__builtin_clz(n)), seg(2*_n, e()), lazy(n,id()) {}
		void set(int x, dat p) {
			push(x);
			seg[x+n] = p;
			build(x);
		}
		void update(int l, int r, lazyT v) {
			push(l);
			push(r++);
			int l0 = l, r0 = r;
			for(l+=n,r+=n;l<r;l>>=1,r>>=1) {
				if(l&1)
					apply(l++,v);
				if(r&1)
					apply(--r,v);
			}
			build(l0);
			build(r0-1);
		}
		dat query(int l, int r) {
			push(l);
			push(r++);
			dat resl = e(), resr = e();
			for(l+=n,r+=n;l<r;l>>=1,r>>=1) {
				if(l&1)
					resl = op(resl, seg[l++]);
				if(r&1)
					resr = op(seg[--r], resr);
			}
			return op(resl,resr);
		}
};
}
using namespace std;
const int INF = 1e6;
struct dat {int l, fi0, fi1;};
dat op(dat x, dat y) {return {x.l,min(x.fi0,y.fi0),min(x.fi1,y.fi1)};}
dat e() {return {0,INF,INF};}
dat app(dat x, int v) {
	if(v == 0)
		return {x.l,x.l,INF};
	if(v == 1)
		return {x.l,INF,x.l};
	if(v == 2)
		return {x.l,x.fi1,x.fi0};
	return x;
}
int comb(int x, int y) {
	if(y < 2)
		return y;
	if(y == 2)
		return (x ^ 1);
	return x;
}
int id() {return 3;}
int main() {
	int n;
	cin >> n;
	bribritt::lazyseg<dat,op,e,int,app,comb,id> seg(2*n+1);
	for(int i=0;i<=2*n;i++)
		seg.set(i, {i, i, INF});
	int t[n];
	long long l[n], r[n], disc[2*n+1];
	for(int i=0;i<n;i++) {
		cin >> t[i] >> l[i] >> r[i];
		disc[2*i] = l[i];
		disc[2*i+1] = ++r[i];
	}
	disc[2*n] = 1;
	sort(disc, disc + 2 * n + 1);
	for(int i=0;i<n;i++) {
		l[i] = lower_bound(disc,disc+2*n+1,l[i])-disc;
		r[i] = lower_bound(disc,disc+2*n+1,r[i])-disc-1;
		if(t[i] == 1)
			seg.update(l[i],r[i],1);
		else if(t[i] == 2)
			seg.update(l[i],r[i],0);
		else
			seg.update(l[i],r[i],2);
		cout << disc[seg.query(0,2*n).fi0] << "\n";
	}
}