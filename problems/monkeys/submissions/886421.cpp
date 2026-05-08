#include <bits/stdc++.h>
using namespace std;
#define int LL
typedef long long LL;
typedef double D;
typedef vector<int> VI;
typedef set<int> SI;
typedef map<int, int> MII;
typedef pair<int, int> PII;
 
#define A first
#define B second
#define SZ(x) int(x.size())
#define PB push_back
#define FR(i, a, b) for (int i = (a); i < (b); i++)
#define FOR(i, n) FR(i, 0, n)
#define RF(i, a, b) for (int i = (a); i >= (b); i--)
#define FRA(a, x) for (auto a: (x))
#define endl '\n'
 
template <typename T> inline void set_min(T &a, T b) {if(b < a) a = b;}
template <typename T> inline void set_max(T &a, T b) {if(b > a) a = b;}
 
void solve() {
	
	int n, k;
	cin >> n >> k;
	
	vector<int> pos(n);
	string dir;
	
	for (int i=0; i<n; i++) cin >> pos[i];
	cin >> dir;
	
	map<int, int> at_pos;
	map<int, int> odd_fixed, even_fixed;
	vector<int> moving;
	
	int ans = 0;

	for (int i=0; i<n; i++) {
		ans += at_pos[pos[i]];
		at_pos[pos[i]]++;
		if (dir[i] == 'L') {
			// fixed
			if (pos[i] % 2 == 0) {
				even_fixed[pos[i] / 2]++;
			}
			else {
				odd_fixed[pos[i] / 2]++;
			}
		}
		else {
			// moving
			moving.PB(pos[i]);
		}
	}
	
	auto construct_pfs = [](const map<int, int>& tpf) {
		map<int, int> ans;
		int tot = 0;
		FRA(x, tpf) {
			tot += x.second;
			ans[x.first] = tot;
		}
		return ans;
	};
	
	map<int, int> odd_pfs = construct_pfs(odd_fixed), even_pfs = construct_pfs(even_fixed);
	
	auto query_leq = [](const map<int, int>& pf, int w) -> LL {
		auto f = pf.upper_bound(w);
		if (f == pf.begin()) return 0;
		return prev(f)->second;
	};
	
	FRA(x, moving) {
		if (x % 2 == 0) {
			ans += query_leq(even_pfs, x/2+k) - query_leq(even_pfs, x/2);
		}
		else {
			ans += query_leq(odd_pfs, x/2+k) - query_leq(odd_pfs, x/2);
		}
	}
	
	cout << ans << endl;
	
}
 
signed main() {
	ios_base::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);
	
	int t = 1;
	// cin >> t;
	while (t--) solve();
	
}