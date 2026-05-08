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
using namespace std;

typedef long long ll;
typedef pair<long long, long long> pll;
typedef tuple<long long, long long, long long> tll;
typedef tuple<long long, long long, long long, long long> qll;
typedef vector<int> vi;
typedef vector<vector<int> > vvi;
typedef vector<long long> vll;
typedef vector<vector<long long> > vvll;
typedef vector<pair<long long, long long> > vpll;
typedef vector<vector<bool> > vvb;
typedef vector<bool> vb;
typedef map<ll, ll> mpll;
typedef priority_queue<ll> pqmaxll;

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

void solve() {
	ll n, r, c;
	cin >> n >> r >> c;

	vpll a(n); vll d(n), e(n);
	for (int i = 0; i < n; i++) {
		cin >> a[i].first >> a[i].second;
		d[i] = a[i].first; e[i] = a[i].second;
	}

	sort(d.begin(), d.end());
	sort(e.begin(), e.end());

	ll y_mi, y_ma;
	ll x_mi, x_ma;

	if (n % 2 == 0) {
		y_mi = d[n / 2 - 1]; y_ma = d[n / 2];
		x_mi = e[n / 2 - 1]; x_ma = e[n / 2];
	}
	else {
		 y_mi = d[n / 2]; y_ma = d[n / 2];
		 x_mi = e[n / 2]; x_ma = e[n / 2];
	}

	for (int i = 0; i < n; i++) {
		cout << max(abs(y_mi - a[i].first), abs(y_ma - a[i].first)) + max(abs(x_mi - a[i].second), abs(x_ma - a[i].second)) << " ";
	}
}

int main() {

	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);

	solve();
	
}