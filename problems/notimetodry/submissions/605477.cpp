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

struct node{
	int s, e, m, val;
	node *l, *r;
	
	node(int S, int E){
		s = S, e = E, m = (s+e)/2;
		val=0;
		if (s!=e){
			l = new node(s, m);
			r = new node(m+1, e);
		}
	}
	void up(int ind, int nv){
		if (s==e)val=nv;
		else{
			if (ind<=m)l->up(ind, nv);
			else r->up(ind, nv);
			val = l->val+r->val;
		}
	}
	int query(int left, int right){
		if (s==left && e==right)return val;
		if (right<=m)return l->query(left, right);
		else if (left>m)return r->query(left, right);
		else return l->query(left, m)+r->query(m+1, right);
	}
}*st;

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, q;
	cin>>n>>q;
	vector<int> vect(n+1);
	vector<int> ans(q);
	vector<vector<pii> > query(n+1);
	for (int i=1; i<=n; ++i)cin>>vect[i];
	for (int i=0, a, b; i<q; ++i)cin>>a>>b, query[b].pb(mp(a, i));
	stack<int> s;
	st = new node(1, n);
	for (int i=1; i<=n; ++i){
		while (s.size()&&vect[s.top()]>vect[i])s.pop();
		if (s.size()&&vect[s.top()]==vect[i])st->up(s.top(), 0);
		st->up(i, 1);
		s.push(i);
		for (auto c:query[i])ans[c.se]=st->query(c.fi, i);
	}
	for (auto a:ans)cout<<a<<"\n";
}