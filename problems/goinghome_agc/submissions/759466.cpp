#include <iostream>
#include <algorithm>
#include <vector>
#include <map>
#include <set>
#include <climits> 
#include <cstring>
#include <queue>
#include <set>
#include <numeric>
using namespace std;
#define int long long
#define vb vector<bool>
#define fi first
#define fr front
#define se second
#define pb push_back
#define pu push
#define pi pair<int, int>
#define mp map<int, int>
#define pq priority_queue<int>
#define vc vector<char>
#define dq deque<int> 
#define vv vector<int> 
#define endl "\n"
// * - value inside, & - address of a memory; int* a = &x; //they cancel each other out, cout << *a (for value inside)
constexpr int maxn = 1e5 + 10;
constexpr int minn = -1e18;
constexpr int mod1 = 998244353;
constexpr int mod2 = 1000000007;
constexpr int64_t inf = 1e18;
int MAX = 1e7;
#define debug(x) cout << 9
int N, X;




int32_t main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

	cin >> N >> X; vector<pi> arr(N); dq left, right;
	for(int i = 0;i < N;i++) {
		cin >> arr[i].fi >> arr[i].se; arr[i].fi -= X;
		if(arr[i].fi < 0) left.pb(i); else right.pb(i);
	}

	int ans = 0;
	int prev = -1; // 0 for left, 1 for right

	while(!left.empty() && !right.empty()) {
		int l = left.front(); int r = right.back();
		if(arr[l].se >= arr[r].se) {
			if(prev != 0) ans += arr[r].fi - arr[l].fi;
			prev = 0;
			arr[l].se += arr[r].se; right.pop_back();
		}
		else {
			//go right
			if(prev != 1) ans += arr[r].fi - arr[l].fi;
			prev = 1;
			arr[r].se += arr[l].se; left.pop_front();
		}
	}
	if(!right.empty()) ans += arr[right.back()].fi;
	if(!left.empty()) ans += - arr[left.front()].fi;
	cout << ans << "\n";
	return 0;
}