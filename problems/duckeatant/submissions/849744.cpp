#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int MAX = 100'007;
int arr[MAX];

struct value{
	ll min, minCount, gcd; 
};

value combine(value left, value right){
	value newValue;
	newValue.min = min(left.min, right.min);
	
	if (left.min == right.min){
		newValue.minCount = left.minCount + right.minCount;
	}
	else if (left.min < right.min){
		newValue.minCount = left.minCount;
	}
	else if (left.min > right.min){
		newValue.minCount = right.minCount;
	}
	
	newValue.gcd = __gcd(left.gcd, right.gcd);
	return newValue;
}

struct node{
	int s, e, m;
	value v;
	node *l = nullptr, *r = nullptr;
	
	node(int ss, int ee){
		s = ss, e = ee;
		m = (s+e)/2;
		
		if (s != e){
			l = new node(s, m);
			r = new node(m+1, e);
			v = combine(l->v, r->v);
		}
		else{
			v.gcd = arr[s];
			v.min = arr[s];
			v.minCount = 1;
		}
	}
	
	//range min
	value query(int qs, int qe){
		if (qs <= s && e <= qe){
			return v;
		}
		
		if (qe <= m){
			return l->query(qs, qe);
		}
		else if (qs > m){
			return r->query(qs, qe);
		}
		else{
			return combine(l->query(qs, m), r->query(m+1, qe));
		}
	}
};

int32_t main(){
	ll n; cin >> n;
	
	for (int x = 0; x < n; x++){
		cin >> arr[x];
	}
	
	ll q; cin >> q;
	node *st = new node(0, n-1);
	
	for (int x = 0; x < q; x++){
		int l, r; cin >> l >> r;
		
		l--; r--;
		
		ll ans = (r-l+1);
		value result = st->query(l, r);
		
		if (result.gcd == result.min){
			ans -= result.minCount;
		}
		
		cout << ans << '\n';
	}
}