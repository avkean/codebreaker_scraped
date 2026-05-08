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

#define int long long
#define endl "\n"

void fastio() {
	ios::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
}

typedef vector<int> vi;
typedef vector<pair<int,int>> vii;
typedef vector<vector<int>> vvi;
typedef vector<vector<pair<int,int>>> vvii;
typedef vector<bool> vb;
typedef vector<vector<char>> vvc;
typedef vector<char> vc;
typedef deque<int> di;
typedef set<int> si;
typedef set<pair<int,int>> sii;
typedef multiset<int> msi;
typedef map<int,int> mii;
typedef unordered_map<int,int> umii;
typedef priority_queue<int> pi;
typedef priority_queue<int, vector<int>, greater<int>> pqMin;
typedef priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pqDij;

int read() {
    int x = 0, f = 1;
    char c = getchar_unlocked();
    while (c < '0' || c > '9') {
        if (c == '-') f = -1;
        c = getchar_unlocked();
    }
    while (c >= '0' && c <= '9') {
        x = x*10 + (c - '0');
        c = getchar_unlocked();
    }
    return x * f;
}
int n, q;
int bs(vi &v, int target) {
	int l = 0, r = n-1;
	while (l <= r) {
		int mid = (l+r)/2;
		if (v[mid] <= target) l = mid + 1;
		else r = mid - 1;
	}
	return r;
}

void solve() {
	cin >> n >> q;
	vi t(n), l(n);
	for (int i = 0; i < n; i++) cin >> t[i];
	for (int i = 0; i < n; i++) cin >> l[i];
	while (q--) {
		int x; cin >> x;
		int idx = bs(t, x);
		cout << l[idx] << endl;
	}
}

int32_t main() {
	fastio();
	solve();
	return 0;
}
