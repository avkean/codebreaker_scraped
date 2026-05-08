#include <bits/stdc++.h>
using namespace std;
#define rep(i,s,n) for(int i=s;i<=n;i++)
#define vi vector<int>
#define pb push_back
#define pii pair<int,int>
#define eb emplace_back
#define fi first
#define se second
#define tup pair<int, pii>

#include "bunnyscore.h"

int par[18][100005];

void init(int N,int Q,int K,int T){
	stack<int>st;
	rep(i,1,N) {
		while(!st.empty() && smaller(i,st.top())) st.pop();
		if(!st.empty()) par[0][i] = st.top();
		else par[0][i] = i;
		st.push(i);
	}
	rep(i,1,17) {
		rep(j,2,N) {
			par[i][j] = par[i-1][par[i-1][j]];
		}
	}
}

int query(int l, int r){
	int res=r;
	for(int i=17;i>=0;i--) {
		if(par[i][r]>=l) {
			res=par[i][r];
			r = res;
		}
	}
    return res;
}