#include <cstdio>
#include <stdio.h>
#include <stdbool.h>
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
#include <cassert>
using namespace std;

#define int long long
#define pii pair<int, int>
#define mp make_pair
#define pb push_back
#define fi first
#define se second

pii combine(pii a, pii b){
	if (a.fi==b.fi)return mp(a.fi, a.se+b.se);
	return min(a, b);
}

struct node{
	int s, e, m, lazy;
	pii val;
	node *l, *r;
	void create(){
		if (l==nullptr){
			l = new node(s, m);
			r = new node(m+1, e);
		}
	}
	void propagate(){
		val.fi+=lazy;
		if (s!=e){
			create();
			l->lazy+=lazy;
			r->lazy+=lazy;
		}
		lazy=0;
	}
	node(int S, int E){
		s = S, e = E, m = (s+e)/2;
		val.fi=lazy=0;
		val.se=e-s+1;
		l=r=nullptr;
	}
	void up(int left, int right, int v){
		propagate();
		if (s==left && e==right)lazy+=v;
		else{
			create();
			if (right<=m)l->up(left, right, v);
			else if (left>m)r->up(left, right, v);
			else l->up(left, m, v), r->up(m+1, right, v);
			r->propagate(), l->propagate();
			val=combine(l->val, r->val);
		}
		
	}
	pii query(int left, int right){
		propagate();
		if (s==left && e==right)return val;
		create();
		if (right<=m)return l->query(left, right);
		else if (left>m)return r->query(left, right);
		else return combine(l->query(left, m), r->query(m+1, right));
	}
}*st;

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, ans=0;
	cin>>n;
	vector<int> vect(n);
	deque<int> mx, mn;
	st = new node(0, n-1);
	for (int i=0; i<n; ++i){
		cin>>vect[i];
		while (mx.size()&&vect[mx.back()]<vect[i]){
			int temp=mx.back();
			mx.pop_back();
			if (mx.size())st->up(mx.back()+1, temp, vect[i]-vect[temp]);
			else st->up(0, temp, vect[i]-vect[temp]);
		}
		mx.pb(i);
		while (mn.size()&&vect[mn.back()]>vect[i]){
			int temp=mn.back();
			mn.pop_back();
			if (mn.size())st->up(mn.back()+1, temp, vect[temp]-vect[i]);
			else st->up(0, temp, vect[temp]-vect[i]);
		}
		mn.pb(i);
		ans+=st->query(0, i).se;
		st->up(0, i, -1);
	}
	cout<<ans;
}