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
#include <random>
#include <fstream>
using namespace std;

#define int long long
#define pii pair<int, int>
#define mp make_pair
#define pb push_back
#define fi first
#define se second

struct line{
	int m, c;
	line (): m(0), c(LLONG_MIN){}
	line (int m, int c): m(m), c(c){}
	int operator()(int x){return m*x+c;}
	bool operator==(line y){return m==y.m&&c==y.c;}
};

struct node{
	int s, e, m;
	line sth;
	node *l, *r;
	node(int s, int e): s(s), e(e), m((s+e)/2), l(nullptr), r(nullptr){}
	void create(){
		if (l!=nullptr)return;
		l = new node(s, m);
		r = new node(m, e);
	}
	void up(line nl){
		bool left = nl(s)>sth(s), mid = nl(m)>sth(m), right = nl(e)>sth(e);
		if (mid)swap(sth, nl);
		if (e-s==1 || nl==line() || left==right)return;
		create();
		if (left!=mid)l->up(nl);
		else r->up(nl);
	}
	int query(int x){
		if (e-s==1)return sth(x);
		if (l==nullptr)return sth(x);
		if (x<m)return max(sth(x), l->query(x));
		else return max(sth(x), r->query(x));
	}
}*lct;

int32_t main(){
	int n, k;
	cin>>n>>k;
	vector<int> vect(n+1), dp(n+1);
	for (int i=1; i<=n; ++i)cin>>vect[i];
	dp[0]=0;
	lct = new node (1, n);
	lct->up(line(0, LLONG_MIN/2));
	for (int i=1; i<=n; ++i){
		dp[i]=max(vect[i], (k*vect[i]+i*i+lct->query(i))/k);
		lct->up(line(-2*i, k*dp[i]+i*i));
	}
	cout<<*max_element(dp.begin(), dp.end());
}
