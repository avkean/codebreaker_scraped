#include "sequence_apio23.h"
#include <bits/stdc++.h>
using namespace std;

#define pii pair<int, int>
#define mp make_pair
#define pb push_back
#define fi first
#define se second

#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

struct node{
	int s, e, m, mn, mx, lazy;
	node *l, *r;
	void create(){
		if (l==nullptr){
			l = new node(s, m);
			r = new node(m+1, e);
		}
	}
	node(int S, int E){
		s = S, e = E, m = (s+e)/2;
		mn=s;
		mx=e;
		lazy=0;
		l=r=nullptr;
	}
	void up(int left, int right, int v){
		if (s==left && e==right)mn+=v, mx+=v, lazy+=v;
		else{
			create();
			if (right<=m)l->up(left, right, v);
			else if (left>m)r->up(left, right, v);
			else l->up(left, m, v), r->up(m+1, right, v);
			mn=min(l->mn, r->mn)+lazy;
			mx=max(l->mx, r->mx)+lazy;
		}
		
	}
	int querymn(int left, int right){
		if (s==left && e==right)return mn;
		create();
		if (right<=m)return l->querymn(left, right)+lazy;
		else if (left>m)return r->querymn(left, right)+lazy;
		else return min(l->querymn(left, m), r->querymn(m+1, right))+lazy;
	}
	int querymx(int left, int right){
		if (s==left && e==right)return mx;
		create();
		if (right<=m)return l->querymx(left, right)+lazy;
		else if (left>m)return r->querymx(left, right)+lazy;
		else return max(l->querymx(left, m), r->querymx(m+1, right))+lazy;
	}
}*st1, *st2;

int sequence(int n, vector<int> a){
	int ans=0;
	vector<int> vect[n+5];
	for (int i=0; i<n; ++i)vect[a[i]].pb(i+1);
	st1 = new node(0, n);
	st2 = new node(0, n);
	for (int i=1; i<=n; ++i){
		for (auto a:vect[i])st1->up(a, n, -2);
		int k=vect[i].size();
		for (int l=0, r=0; l<k&&r<k; ++l)while (r<k){
			if (st1->querymn(vect[i][r], n)<=st1->querymx(0, vect[i][l]-1)&&st2->querymx(vect[i][r], n)>=st2->querymn(0, vect[i][l]-1))ans=max(ans, r-l+1);
			else break;
			++r;
		}
		for (auto a:vect[i])st2->up(a, n, -2);
	}
	return ans;
}