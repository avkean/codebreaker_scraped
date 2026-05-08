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

//        _
//  _   _| |__
// | | | | '_ \
// | |_| | | | |
//  \__, |_| |_|
//  |___/         copyright

ll n, k;
vll mines;
vpll monsters;
vb detonated;

void solve() {
	cin >> n >> k;
	
	monsters.resize(n);
	mines.resize(k+1, -INF);
	detonated.resize(k+2, false);
	
	for (ll i = 0; i < n; i++) cin >> monsters[i].fi >> monsters[i].se;
	for (ll i = 1; i <= k; i++) cin >> mines[i];
	
	sort(monsters.begin(), monsters.end());
	sort(mines.begin(), mines.end());
	mines.emplace_back(INF);
	
	ll j = 0;
	ll ans = 0;
	
	for (ll i = 0; i < n; i++) {
		while (j < k && mines[j+1] <= monsters[i].fi) j++;
		
		ll distL = monsters[i].fi - mines[j];
		ll distR = mines[j+1] - monsters[i].fi;
		
		if (!detonated[j]) distL++;
		if (!detonated[j+1]) distR++;
		
		if (monsters[i].se < min(distL, distR)) {
			ans += monsters[i].se;
		}
		else if (distR <= distL) {
			detonated[j+1] = true;
			ans += distR;
		}
		else {
			detonated[j] = true;
			ans += distL;
		}
	}
	
	cout << ans << "\n";
}	

int main() {

	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);
	
	solve();
	
	return 0;
}
