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
	int s, e, m, val, lazy, in;
	node *l, *r;
	void create(){
		if (l==nullptr){
			l = new node(s, m);
			r = new node(m+1, e);
		}
	}
	void propagate(){
		val+=lazy*in;
		if (s!=e){
			create();
			l->lazy+=lazy;
			r->lazy+=lazy;
		}
		lazy=0;
	}
	node(int S, int E){
		s = S, e = E, m = (s+e)/2;
		val=lazy=0;
		in=e-s+1;
		l=r=nullptr;
	}
	void up(int left, int right, int v){
		if (left>right)return;
		propagate();
		if (s==left && e==right)lazy+=v;
		else{
			create();
			if (right<=m)l->up(left, right, v);
			else if (left>m)r->up(left, right, v);
			else l->up(left, m, v), r->up(m+1, right, v);
			r->propagate(), l->propagate();
			val=l->val+r->val;
			in=l->in+r->in;
		}
		
	}
	int query(int left, int right){
		if (left>right)return 0;
		propagate();
		if (s==left && e==right)return val;
		create();
		if (right<=m)return l->query(left, right);
		else if (left>m)return r->query(left, right);
		else return l->query(left, m)+r->query(m+1, right);
	}
	void del(int i){
		propagate();
		if (s==e)val=lazy=in=0;
		else{
			create();
			if (i<=m)l->del(i);
			else r->del(i);
			r->propagate(), l->propagate();
			val=l->val+r->val;
			in=l->in+r->in;
		}
	}
}*st;

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, ans=0;
	cin>>n;
	map<int, int> prev, prev2;
	st = new node(1, n);
	for (int i=1, a; i<=n; ++i){
		cin>>a;
		ans+=st->query(prev[a]+1, i-2);
		st->up(prev[a]+1, i-1, 1);
		st->up(prev2[a]+1, prev[a]-1, -1);
		if (prev[a])st->del(prev[a]);
		prev2[a]=prev[a];
		prev[a]=i;
	}
	cout<<ans;
}