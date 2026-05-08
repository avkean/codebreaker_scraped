#include "ballgame.h"
#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pi pair<int, int>
#define mp make_pair

#define fir first
#define sec second

const ll inf = 1e18;
const ll mod = 1e9 + 7;

const ll MAX = 500'001; 
ll n;

int ft[MAX]; 

int ls(int x) {
	return (x & (-x));
}

int query(int p) {
	int sum = 0;
	for(; p; p -= ls(p)) {
		sum += ft[p] % mod;
		sum %= mod; 
	}
	return sum; 
}

void update(int p, int v) {
	for(; p <= n; p += (p & -p)) {
		ft[p] += v % mod;
		ft[p] %= mod;
	}
}

int ballgame(int N, int L, int D, int H[], int C[]) {
	fill(ft, ft + MAX, 0); 
	n = N; 
	
	pi arr[n];
	for(int i = 0; i < n; i++) arr[i] = mp(H[i], C[i]); 
	
	ll pos[N]; 
	for(int i = 0; i < n; i++) pos[i] = C[i]; 
	
	sort(pos, pos + n); 
	sort(arr, arr + n); 
	
	ll dp[n + 1];
	
	//base case
	dp[1] = 1;
	ll org_pos = lower_bound(pos, pos + N, arr[0].sec) - pos + 1; 
	
	update(org_pos, 1); 
	
	for(int i = 2; i <= n; i++) {
		//converted from 0-idx to 1-idx
		ll l = lower_bound(pos, pos + N, arr[i - 1].sec - D) - pos;
		ll r = upper_bound(pos, pos + N, arr[i - 1].sec + D) - pos;
		
		dp[i] = ((query(r) % mod) - (query(l) % mod) + mod) % mod; 
		
		//converted to 1-idx alr
		ll cur_pos = lower_bound(pos, pos + N, arr[i - 1].sec) - pos + 1; 
		update(cur_pos, dp[i]); 
	}
	
	return dp[n] % mod; 
}

/*
sort by height.

instead of going from tall to short, we will go from short to tall. 

let dp[i] represent no. valid ways to reach the i-th shortest station. (the n-th shortest would be the tallest) 

base case: dp[1] = 1; 

this is because, we MUST go to the shortest path, where else we need not go to the other paths. 

case 1: there is no shorter station within range

in a segment tree, based on sorted position, we can update the tree from 0-N. That means for each i during our dp, 
there will be no element taller than arr[i] in the segtree.

to find the bounds of element i, in the pos array:
range = [lower_bound(pos, pos + N, i - D)] to [upper_bound(pos, pos + N, i + D) - 1]

if(sum of range == 0) dp[i] = 0; 

case2: there is a shorter station within range

dp[i] = sum of range. 

_____________________


thereby, final ans = dp[N]; 

*/

