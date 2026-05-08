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
int N;



int32_t main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

	cin >> N; vector<pi> s;
	s.push_back(make_pair(0, 0));
	while(N--) {
		int a; cin >> a;
		if(a == 2) {
			 s.pop_back();
		}
		else if(a == 1) {
			char c; cin >> c; 
			int nb;
			int top = s.back().fi;
			if(c == '(') {
				nb = top + 1;
			}
			else nb = top - 1;
			int pfx = min(s.back().se, nb);
			s.pb({nb, pfx});
		}
		if(s.back().fi == 0 && s.back().se >= 0) cout << "YES\n";
		else cout << "NO\n";
	}

	
	return 0;
}