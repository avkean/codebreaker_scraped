#include <bits/stdc++.h>
using namespace std;

struct node{
	int s, e, m;
	int v = 0;
	node *lhs = nullptr, *rhs = nullptr;
	node(int s, int e) : s(s), e(e), m((s + e) >> 1){
		if (s == e){
			return;
		}
		lhs = new node(s, m);
		rhs = new node(m + 1, e);
		
	}
	void update(int p, int x){
		if (s == e){
			v = x;
			return;
		}
		if (p <= m){
			lhs->update(p, x);
		}
		else{
			rhs->update(p, x);
		}
		v = min(lhs->v, rhs->v);
	}
	int query(int l, int r){
		if (l <= s && e <= r){
			return v;
		}
		int res = INT_MAX;
		if (l <= m){
			res = min(res, lhs->query(l, r));
					  }
					  
if (r >= m + 1){
	res = min(res, rhs->query(l, r));
			  }
			  return res;
	}
			  };

int main(){
	 int n,q ;
	cin >> n >> q;
	node *root = new node(0, n - 1);
	while (q--){
		int t, a, b;
		cin >> t >> a >> b;
		if (t == 1){
			root->update(a, b);
		}
		else{
			cout << root->query(a, b) << '\n';
		}
	}
	
}