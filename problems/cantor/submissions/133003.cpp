#include "cantor.h"
#include <bits/stdc++.h>
using namespace std;

typedef long long int ll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef long double ld;
typedef unsigned int ui;
#define mp make_pair
#define pb push_back
#define vi vector<int>
#define ti tuple<ll,ll,ll>
#define ff first
#define ss second
#define FOR(i,a,b) for(ll i=(a); i<(b); i++)
#define all(x) (x).begin(),(x).end()
#define sz(x) (int)(x).size()
#define nl '\n'
#define cma <<','<<
ll mod = 998244353;
ll inf = 1e18;
const ll maxn = 1005;

pair<int,int> solve(int n){
	int x,y;
	int lo = 0, hi = n+1;
	while(hi-lo > 1){
		int m = (hi+lo)/2;
		if(m==n){
			hi = n;
			break;
		}
		int a,b; 
		a = count(1,m,1,n);
		b = count(m+1,n,1,n);
		int cross = a+b - n*n +1;
		int left = a - cross/2;
		if(left < m*n){
			hi = m;
		}else lo = m;
	}
	x = hi;
	lo = 0, hi = n+1;
	while(hi-lo > 1){
		int m = (hi+lo)/2;
		if(m==n){
			hi = n;
			break;
		}
		int a,b; 
		a = count(1,n,1,m);
		b = count(1,n,m+1,n);
		int cross = a+b - n*n +1;
		int down = a - cross/2;
		if(down < m*n){
			hi = m;
		}else lo = m;
	}
	y = hi;
	return {x,y};
}
