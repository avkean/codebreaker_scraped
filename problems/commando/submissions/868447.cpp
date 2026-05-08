#include <bits/stdc++.h>
#define int long long
using namespace std;
constexpr int inf = 1e18;
struct Line {
	mutable int k, m, p;
	bool operator<(const Line& o) const { return k < o.k; }
	bool operator<(int x) const { return p < x; }
};  // (for doubles, use inf = 1/.0, div(a,b) = a/b)
struct CHT : multiset<Line, less<>> {
	int q = 1ll; //1 if max hull
	int div(int a, int b) { // floored division
		return a / b - ((a ^ b) < 0ll && a % b);
	}
	bool isect(iterator x, iterator y) {
		if (y == end()) return x->p = inf, 0ll;
		if (x->k == y->k) x->p = x->m > y->m ? inf : -inf;
		else x->p = div(y->m - x->m, x->k - y->k);
		return x->p >= y->p;
	}
	void add_line(int k, int m) { //y = kx + m
		auto z = insert({ k * q, m * q, 0ll }), y = z++, x = y;
		while (isect(y, z)) z = erase(z);
		if (x != begin() && isect(--x, y)) isect(x, y = erase(y));
		while ((y = x) != begin() && (--x)->p >= y->p)
			isect(x, erase(y));
	}
	int get_val(int x) {
		auto l = *lower_bound(x);
		return (l.k * x + l.m) * q;
	}
};


constexpr int mod = 1e9+7;
int32_t main(){
	ios_base::sync_with_stdio(0);cin.tie(0);
	int n; cin>>n;
	int a,b,c; cin>>a>>b>>c;
	CHT cht;
	int psum = 0;
	int curmax = 0;
	cht.add_line(0,0);
	for(int x = 0; x < n; ++x){
		int g; cin>>g;
		psum += g;
		curmax = cht.get_val(psum);
		curmax += a*psum*psum + b*psum + c;
		cht.add_line(-2*a*psum, curmax + a*psum*psum - b*psum);
	}
	cout<<curmax;
	
	
	return 0;
}