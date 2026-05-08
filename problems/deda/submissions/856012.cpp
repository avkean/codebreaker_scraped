#include <bits/stdc++.h>
using namespace std;

#define int long long
#define pi pair<int, int>
#define mp make_pair

#define fir first
#define sec second

const int inf = 1e18; 
const int MAX = 1e6;

bool DEBUG = 1;

struct node {
	node *l, *r;
	int s, e, m;
	
	int stop = inf;
	
	node(int s_, int e_) : s(s_), e(e_)	{
		if(s == e) {
			return; 
		}
		
		m = (s + e) / 2;
		
		l = new node(s, m);
		r = new node(m + 1, e);
	}
	
	void upd(int p, int v) {
		if(s == e && s == p) {
			stop = v; 
			return;
		}
		
		if(p <= m) l -> upd(p, v);
		else r -> upd(p, v); 
		
		stop = min(l -> stop, r -> stop); 
		return;
	}
	
	int bsta(int left, int right, int x) {
		if(s == e) {
			if(stop <= x) return s;
			else return -1; 
		}
		
		if(left <= m && l -> stop <= x) {
			int res = l -> bsta(left, right, x);
			if(res != -1) return res;
		}
		
		if(right > m && r -> stop <= x) {
			return r -> bsta(left, right, x);
		}
		
		return (int) -1; 
	}
};

int32_t main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	
	int n, q;
	cin >> n >> q;
	
	node seg(1, n); 
	
	while(q--) {
		char t;
		cin >> t;
		
		if(t == 'M') {
			int x, c;
			cin >> x >> c;
			
			seg.upd(c, x);
		}
		
		else {
			int y, b;
			cin >> y >> b;
			
			cout << seg.bsta(b, n, y) << '\n'; 
		}
	}
}


/*

at x, a gets out

find the smallest child >= b that has travelled <= y. 

sort the segtree by age.

when a child gets off, update on the segtree the stop they got off on

notice that segtree is already sorted by age. 

--> can store the minimum stop at each node-interval.
the first node that contains the minimum will be the youngest child 

___________________

*/
