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
			val = max(l->val, r->val);
		}
	}
	int query(int left, int right){
		if (left>right)return 0;
		if (s==left && e==right)return val;
		if (right<=m)return l->query(left, right);
		else if (left>m)return r->query(left, right);
		else return max(l->query(left, m), r->query(m+1, right));
	}
}*st;

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, k, q, a, b;
	cin>>n>>k;
	vector<int> vect(n+1), prev(k+1, 0), l(n+1, 1);
	st = new node(1, n);
	for (int i=1, c=1; i<=n; ++i){
		cin>>vect[i];
		c=max(c, prev[vect[i]]+1);
		prev[vect[i]]=i;
		l[i]=c;
		st->up(i, i-c+1);
	}
	cin>>q;
	while (q--){
		cin>>a>>b;
		int low=a-1, high=b+1;
		while (low+1<high){
			int mid=(low+high)/2;
			if (l[mid]<a)low=mid;
			else high=mid;
		}
		cout<<max(st->query(high, b), min(high-1, b)-max(l[high-1], a)+1)<<"\n";
	}
}