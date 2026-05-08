#include <iostream>
#include <vector>
#include <array>
#include <string>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <map>
#include <unordered_map>
#include <set>
#include <unordered_set>
#include <stack>
#include <queue>
#include <deque>
#include <bitset>
#include <tuple>
#include <utility>
#include <numeric>
#include <functional>
#include <limits>
#include <climits>
#include <cassert>
#include <cstring>
#include <random>
#include <chrono>
#include <fstream>
using namespace std;
 
typedef long long ll;
typedef unsigned long long ull;
typedef pair<ll, ll> pll;
typedef tuple<ll, ll, ll> tll;
typedef tuple<ll,ll,ll,ll> qll;
typedef tuple<ll,ll,ll,ll,ll> qtll;
typedef vector<int> vi;
typedef vector<vector<int> > vvi;
typedef vector<ll> vll;
typedef vector<vector<ll> > vvll;
typedef vector<vector<vector<ll> > > vvvll;
typedef vector<pair<ll,ll> > vpll;
typedef vector<vector<pair<ll,ll> > > vvpll;
typedef vector<tuple<ll,ll,ll> > vtll;
typedef vector<tuple<ll,ll,ll,ll> > vqll;
typedef vector<bool> vb;
typedef vector<vector<bool> > vvb;
typedef map<ll, ll> mpll;
typedef unordered_map<ll, ll> umpll;
typedef priority_queue<ll> pqmaxll;
typedef priority_queue<ll, vector<ll>, greater<ll> > pqminll;
typedef priority_queue<pll> pqmaxpll;
typedef priority_queue<pll, vector<pll>, greater<pll> > pqminpll;
#define fi first
#define se second
 
const long long INF = 1000000000000000067;
const long long M1 = 998244353;
const long long M2 = 1000000007;
const long long M3 = 1000000009;
 
//        _
//  _   _| |__
// | | | | '_ \
// | |_| | | | |
//  \__, |_| |_|
//  |___/         copyright

ll n, g;
vll s, psum;
vll prevDP, currDP;

inline ll C(ll l, ll r) {
	return (r-l+1)*(psum[r]-psum[l-1]);
}

void dnc(ll l, ll r, ll optl, ll optr) {
	if (l > r) return;
	
	ll mid = (l + r) / 2;
	
	ll best = INF, best_k = -1;
	
	for (ll k = optl; k <= min(mid, optr); k++) {
		ll val = prevDP[k-1] + C(k,mid);
		if (best >= val) {
			best = val;
			best_k = k;
		}
	}
	
	currDP[mid] = best;
	
	dnc(l, mid-1, optl, best_k);
	dnc(mid+1, r, best_k, optr);
}

void solve() {
	/*
	 * Given N prisoners and G guards, the i-th prisoner having S_i intelligence,
	 * minimise the total escaping possibility over all the prisoners
	 * 
	 * ----------------------------------------------------------------------------------------------------------------------------------------------
	 * 
	 * DP State:
	 * 
	 * Let C(l,r) be defined as the cost function, 
	 * and dp[i][j] be defined as the minimum escaping possiblilty
	 * considering only the first i prisoners and only using j guards.
	 * 
	 * ----------------------------------------------------------------------------------------------------------------------------------------------
	 * 
	 * Recurrence Relation:
	 * 
	 *             i-1
	 * dp[i][j] =  min { dp[k-1][j-1] + C(k, i) }
	 *             k=1
	 *                                   r
	 * whereby C(l, r) = (r-l+1) * summation {S_i} and dp[0][0] = 0 (base case).
	 *                                 i = l
	 * ----------------------------------------------------------------------------------------------------------------------------------------------
	 * 
	 * Lemma 1: The cost function C(l,r) obeys the quadrangle inequality.
	 * 
	 * Definition of the quadrangle inequality:
	 * For 1 <= a <= b <= c <= d <= n, C(a,c) + C(b,d) <= C(a,d) + C(b,c).
	 * 
	 * Proof for Lemma 1:
	 * 
	 * Let LHS = C(a,c) + C(b,d) and RHS = C(a,d) + C(b,c).
	 * 
	 * LHS = C(a,c) + C(b,d)
	 *                     c                           d
	 *     = (c-a+1) * summation {S_i} + (d-b+1) * summation {S_i}
	 *                   i = a                       i = b
	 *                     c                            c                 d
	 *     = (c-a+1) * summation {S_i} + (d-b+1) * (summation {S_i} + summation {S_i})
	 *                   i = a                        i = b            i = c+1
	 * 
	 * 
	 * RHS = C(a,d) + C(b,c)
	 *                     d                           c
	 *     = (d-a+1) * summation {S_i} + (c-b+1) * summation {S_i}
	 *                   i = a                       i = b
	 *                      c                 d                            c
	 *     = (d-a+1) * (summation {S_i} + summation {S_i}) + (c-b+1) * summation {S_i}
	 *                    i = a             i = c+1                      i = b
	 * 
	 *                                         c                                       c                                         d
	 * RHS - LHS = ( (d-a+1) - (c-a+1) ) * summation {S_i} + ( (c-b+1) - (d-b+1) ) summation {S_i} + ( (d-a+1) - (d-b+1) ) * summation {S_i}
	 *                                       i = a                                   i = b                                    i = c+1
	 *                         c                         c                         d
	 *           = (d-c) * summation {S_i} - (d-c) * summation {S_i} + (b-a) * summation {S_i}
	 *                       i = a                     i = b                    i = c+1
	 *                       b - 1                       d
	 *           = (d-c) * summation {S_i} + (b-a) * summation {S_i}
	 *                       i = a                    i = c+1
	 * 
	 * As 1 <= a <= b <= c <= d <= n and S_i is positive for all 1 <= i <= n,
	 * 
	 * RHS - LHS >= 0 ==> LHS <= RHS
	 * 
	 * Subbing back LHS and RHS,
	 * 
	 * C(a,c) + C(b,d) <= C(a,d) + C(b,c) (proven)
	 * 
	 * ----------------------------------------------------------------------------------------------------------------------------------------------
	 * 
	 * Lemma 2:
	 * 
	 * Let opt(i,j) be defined as the rightmost k to choose for the such that the cost is minimised last segment when the segment ends at index i and using a fixed number of j guards.
	 * 
	 * It can be shown that opt(i,j) <= opt(i+1,j).
	 * 
	 * Proof for Lemma 2:
	 * 
	 * Let c = i and d = i+1
	 * Let b = opt(c,j) and a = opt(d,j) such that b > a.
	 * 
	 * By definition of the opt() function,
	 * C(b,c) <= C(a,c) and C(a,d) < C(b,d)
	 * 
	 * Adding both inequalities together,
	 * C(a,d) + C(b,c) < C(a,c) + C(b,d) --> contradiction!
	 * 
	 * This violates the quadrangle inequality of the cost function.
	 * 
	 * Hence it is proven by contradiction that opt(i,j) <= opt(i+1,j).
	 * 
	 * Thus, it is proven using induction that opt(i,j) is a non-decreasing function.
	 * 
	 * ----------------------------------------------------------------------------------------------------------------------------------------------
	 * 
	 * 
	*/
	
	cin >> n >> g;
	
	s.resize(n+1); psum.resize(n+1, 0);
	
	for (ll i = 1; i <= n; i++) {
		cin >> s[i];
		psum[i] = psum[i-1] + s[i];
	}
	
	prevDP.resize(n+1,INF); currDP.resize(n+1);
	prevDP[0] = 0;
	
	for (ll i = 0; i < g; i++) {
		dnc(1, n, 1, n);
		swap(prevDP, currDP);
	}

	cout << prevDP[n] << "\n";
}

int main() {

	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);
	
	solve();
	
	return 0;
}