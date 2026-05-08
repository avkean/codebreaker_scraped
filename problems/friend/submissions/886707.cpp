#include "friend.h"
#include <bits/stdc++.h>
using namespace std;

#define MOD1 1000000007
#define MOD2 998244353
#define fir first
#define sec second

#define pushf push_front
#define pushb push_back
#define popf pop_front
#define popb pop_back
#define mp make_pair
#define all(a) a.begin(), a.end()
#define lbound(v, x) lower_bound(all(v), x) - v.begin()
#define ubound(v, x) upper_bound(all(v), x) - v.begin()
#define chmax(a, b) a = max(a, b)
#define chmin(a, b) a = min(a, b)

#define FOR1(a) for (int _ = 0; _ < (a); ++_)
#define FOR2(i, a) for (int i = 0; i < (a); ++i)
#define FOR3(i, a, b) for (int i = (a); i < (b); ++i)
#define RFOR1(a) for (int _ = (a)-1; _ >= 0; --_)
#define RFOR2(i, a) for (int i = (a)-1; i >= 0; --i)
#define RFOR3(i, a, b) for (int i = (b)-1; i >= (a); --i)
#define overload3(a, b, c, d, ...) d
// Always choose the fourth argument to call. Hence, which function to call is determined by the number of given arguments.
#define REP(...) overload3(__VA_ARGS__, FOR3, FOR2, FOR1)(__VA_ARGS__)
#define RREP(...) overload3(__VA_ARGS__, RFOR3, RFOR2, RFOR1)(__VA_ARGS__)

typedef long long ll;
typedef pair<int, int> pii;
typedef vector<int> vi;
typedef pair<ll, ll> pll;
typedef vector<ll> vll;
typedef vector<bool> vb;
typedef vector<char> vc;
typedef vector<string> vs;
typedef vector<pii> vpii;
typedef vector<pll> vpll;
typedef vector<vi> vvi;
typedef vector<vll> vvll;
typedef vector<vb> vvb;
typedef vector<vc> vvc;
typedef vector<vpii> vvpii;
typedef vector<vpll> vvpll;
typedef queue<int> qi;
typedef queue<ll> qll;
typedef queue<pii> qpii;
typedef queue<pll> qpll;
typedef deque<int> dqi;
typedef deque<ll> dqll;
typedef deque<pii> dqpii;
typedef deque<pll> dqpll;


int findSample(int n, int w[], int hos[], int pro[]) {
	vvll ans(n, vll(2));
	REP(i, n) {
		ans[i][1] = w[i];
		ans[i][0] = 0;
	}
	RREP(i, 1, n) {
		ll ans1 = ans[hos[i]][1] + ans[i][1];
		ll ans2 = ans[hos[i]][1] + ans[i][0];
		ll ans3 = ans[hos[i]][0] + ans[i][1];
		ll ans4 = ans[hos[i]][0] + ans[i][0];
		if (pro[i] == 0) {
			ans[hos[i]][1] = ans2;
			ans[hos[i]][0] = max(ans3, ans4);
		}
		else if (pro[i] == 1) {
			ans[hos[i]][1] = max(ans1, max(ans2, ans3));
			ans[hos[i]][0] = ans4;
		}
		else {
			ans[hos[i]][1] = max(ans2, ans3);
			ans[hos[i]][0] = ans4;
		}
	}
	return max(ans[0][0], ans[0][1]);
}
