#include <bits/stdc++.h>
using namespace std;

#define int long long
#define pi pair<int, int>
#define mp make_pair

#define fir first
#define sec second

bool DEBUG = 1;

const int inf = 1e9; 
const int MAX = 100001;

int arr[MAX]; 

struct node {
	node *l, *r;
	int s, e, m, val;
	
	void combine() {
		val = l -> val + r -> val; 
		return; 
	}
	
	node(int s_, int e_) : s(s_), e(e_) {
		if(s == e) {
			val = arr[s];
			return; 
		}
		
		m = (s + e) / 2; 
		
		l =  new node(s, m);
		r = new node(m + 1, e);
		
		combine(); 
	}
	
	void set(int p, int v) {
		if(s == p && e == p) {
			val = v;
			return;
		}
		
		if(p <= m) l -> set(p, v);
		else r -> set(p, v); 
		
		combine(); 
	}
	
	void upd(int left, int right, int div) {
		if(val == 0) return;
		if(right < s || left > e) return;
		
		if(s == e) {
			val /= div; 
			return;
		}
		
		l -> upd(left, right, div);
		r -> upd(left, right, div); 
		
		combine(); 
	}
	
	int qry(int left, int right) {
		if(left > e || right < s) return 0;
		if(left <= s && right >= e) return val;
		
		return l -> qry(left, right) + r -> qry(left, right); 
	}
};

int32_t main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n, q, k;
	cin >> n >> q >> k;
	
	for(int i = 1; i <= n; i++) {
		cin >> arr[i]; 
	}
	
	node seg(0, n); 
	
	while(q--) {
		int type, l, r; 
		cin >> type >> l >> r;
		
		if(type == 1) {
			seg.set(l, r);
		}
		
		else if(type == 2 && k != 1) {
			seg.upd(l, r, k); 
		}
		
		else if(type == 3) {
			cout << seg.qry(l, r) << '\n'; 
		}
	}
}

/*
 1  0 0 0 0 0
-1  0 0 0 0 0, prevprev = 0, prev = 0, cur = 1
-2  1 0 0 0 0, prevprev = 0, prev = 1, cur = 2
-1 -1 1 0 0 0, prevprev = 1, prev = 2, cur = 3


*/
