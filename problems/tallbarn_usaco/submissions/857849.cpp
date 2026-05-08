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
typedef long double ld;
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
const long long MAX_N = 3e5;

//        _
//  _   _| |__
// | | | | '_ \
// | |_| | | | |
//  \__, |_| |_|
//  |___/         copyright

ll n, k;
vector<ld> a;

ld calc_cows(ld inv_lmb, ld a) {
	return ((-1 + sqrt(1 + 4 * a * inv_lmb)) / 2);
}

ll f(ld lmb) {
	//cout << "lmb: " << lmb << "\n";
	ll cows = 0;
	ld inv_lmb = 1/lmb;
	
	for (ll i = 0; i < n; i++) {
		cows += floor(calc_cows(inv_lmb, a[i]));
	}
	
	return cows;
}

void solve() {
	cin >> n >> k;

	a.resize(n);
	
	k -= n;
	
	for (ll i = 0; i < n; i++) cin >> a[i];
	
	ld low = 0, high = 1e12, mid;
	ld lmb; ll cows;
	
	
	for (ll i = 0; i < 100; i++) {
		mid = (low + high) / 2;
		
		ll c = f(mid); 
		
		if (c > k) {
			low = mid;
		}
		else {
			high = mid;
			lmb = mid;
			cows = c;
		}
	}
	
	ld inv_lmb = 1/lmb;
	ld ans = 0;
	
	for (ll i = 0; i < n; i++) {
		ll c = floor(calc_cows(inv_lmb, a[i]));
		ans += a[i]/((ld)(c+1));
	}
	
	ans -= ((ld)(k - cows)) * lmb;
	
	cout << fixed << setprecision(7) << ans << "\n";
}	

int main() {

	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);
	
	solve();
	
	return 0;
}
