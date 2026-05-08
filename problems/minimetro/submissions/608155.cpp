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
	int n, m, L, R, ans=0;
	cin>>n>>m>>L>>R;
	vector<int> vect(n+1), c(n, 0), dp(n+1, LLONG_MIN/2);
	for (int i=1; i<=n; ++i)cin>>vect[i];
	for (int i=1; i<n; ++i)cin>>c[i], ans+=c[i];
	dp[0]=0;
	st = new node(1, n);
	vector<int> cl(m+1, 0), cr(m+1, 0);
	for (int i=1, l=1, r=1, ul=0, ur=0; i<=n; ++i){
		if (!cl[vect[i]])++ul;
		++cl[vect[i]];
		while (ul>R){
			--cl[vect[l]];
			if (!cl[vect[l]])--ul;
			++l;
		}
		
		if (!cr[vect[i]])++ur;
		++cr[vect[i]];
		while (ur>L||(ur==L&&cr[vect[r]]!=1)){
			--cr[vect[r]];
			if (!cr[vect[r]])--ur;
			++r;
		}
		st->up(i, dp[i-1]+c[i-1]);
		if (L<=ur&&ul<=R)dp[i]=st->query(l, r);
	}
	if (dp[n]<0)cout<<-1;
	else cout<<ans-dp[n];
}