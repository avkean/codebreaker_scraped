#include <iostream>
#include <map>
#include <vector>
#include <climits>
#include <stack>
#include <string>
#include <queue>
#include <algorithm>
#include <set>
#include <unordered_set>
#include <unordered_map>
#include <cmath>
#include <cctype>
#include <bitset>
#include <iomanip>
#include <cstring>
#include <numeric>
using namespace std;

#define int long long
#define pb push_back
#define mp make_pair
#define pii pair<int, int>
#define fi first
#define se second

struct node{
	int s, e, m, val, lazy;
	node *l, *r;
	void create(){
		if (l==nullptr){
			l = new node(s, m);
			r = new node(m+1, e);
		}
	}
	void propagate(){
		if (!lazy)return;
		val=e-s+1-val;
		if (s!=e){
			create();
			l->lazy^=lazy;
			r->lazy^=lazy;
		}
		lazy=0;
	}
	node(int S, int E){
		s = S, e = E, m = (s+e)/2;
		val=e-s+1;
		lazy=0;
		l=r=nullptr;
	}
	void up(int left, int right){
		propagate();
		if (s==left && e==right)lazy^=1;
		else{
			create();
			if (right<=m)l->up(left, right);
			else if (left>m)r->up(left, right);
			else l->up(left, m), r->up(m+1, right);
			r->propagate(), l->propagate();
			val=l->val+r->val;
		}
		
	}
	int query(){
		propagate();
		if (s==e)return s;
		create();
		r->propagate();
		if (r->val)return r->query();
		return l->query();
	}
}*st;

bool custom(pii a, pii b){
	return a.fi-a.se>b.fi-b.se;
}

int32_t main(){
	int n, m, b, k, t, l, r, ans=0;
	string s;
	cin>>n>>m>>b>>k>>s;
	vector<int> choose;
	vector<pii> vect(n, mp(0, 0));
	st = new node(0, n-1);
	while (m--){
		cin>>t;
		if (t==1)choose.pb(st->query());
		else cin>>l>>r, st->up(l, r);
	}
	for (int i=0; i<k; ++i){
		if (s[i]=='B')++vect[choose[i]].fi;
		else ++vect[choose[i]].se;
	}
	sort(vect.begin(), vect.end(), custom);
	for (int i=0; i<n; ++i){
		if (i<b)ans+=vect[i].fi;
		else ans+=vect[i].se;
	}
	cout<<ans;
}
