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
typedef priority_queue<int> pqi;
typedef priority_queue<ll> pqll;
typedef priority_queue<pii> pqpii;
typedef priority_queue<pll> pqpll;
typedef priority_queue<int, vi, greater<int> > r_pqi;
typedef priority_queue<ll, vll, greater<ll> > r_pqll;
typedef priority_queue<pii, vpii, greater<pii> > r_pqpii;
typedef priority_queue<pll, vpll, greater<pll> > r_pqpll;

const int maxn = 1e5, inf = 1e9+5;

int n, k;
vi M, D;

bool check(int m) {
	vi dp(n);
	if(M[0] - m > D[0]) {
		return false;
	}
	dp[0] = ubound(D, (M[0] > D[0] ? M[0] : M[0] + m));
	REP(i, 1, n) {
		int j = dp[i-1];
		if(j == k) {
			return true;
		}
		if(M[i] > D[j]) {
			if(M[i] - M[i-1] < m && D[(i == 1 ? 0 : dp[i-2])] >= M[i] - m) {
				dp[i] = ubound(D, M[i-1] + m);
			}
			else {
				if(M[i] - m > D[j]) {
					return false;
				}
				dp[i] = ubound(D, M[i]);
			}
		}
		else {
			dp[i] = ubound(D, M[i] + m);
		}
	}
	return dp[n-1] == k;
}

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>n>>k;
	M = vi(n);
	D = vi(k);
	REP(i, n) {
		cin>>M[i];
	}
	REP(i, k) {
		cin>>D[i];
	}
	int lo = 0, hi = inf;
	while(lo < hi) {
		int mid = (lo + hi) / 2;
		if(check(mid)) {
			hi = mid;
		}
		else {
			lo = mid + 1;
		}
	}
	if(lo == inf) {
		cout<<-1<<endl;
		return 0;
	}
	cout<<lo<<endl;
	vc ans(n, 'R');
	vi dp(n);
	if(M[0] > D[0]) {
		dp[0] = ubound(D, M[0]);
		ans[0] = 'L';
	}
	else {
		dp[0] = ubound(D, M[0] + lo);
		ans[0] = 'R';
	}
	REP(i, 1, n) {
		int j = dp[i-1];
		if(j == k) {
			break;
		}
		if(M[i] > D[j]) {
			if(M[i] - M[i-1] < lo && D[(i == 1 ? 0 : dp[i-2])] >= M[i] - lo) {
				dp[i] = ubound(D, M[i-1] + lo);
				ans[i] = 'D';
			}
			else {
				dp[i] = ubound(D, M[i]);
				ans[i] = 'L';
			}
		}
		else {
			dp[i] = ubound(D, M[i] + lo);
			ans[i] = 'R';
		}
	}
	RREP(i, n) {
		if(ans[i] == 'D') {
			ans[i-1] = 'R';
			ans[i] = 'L';
		}
	}
	REP(i, n) {
		cout<<ans[i];
	}
}