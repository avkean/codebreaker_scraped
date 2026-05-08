#include <iostream>
#include <algorithm>
#include <vector>
#include <cstring>
#include <map>
#include <unordered_map>
#include <set>
#include <queue>
#include <stack>
#include <cmath>
#include <climits>
#include <iomanip>
using namespace std;

#define MOD 1000000007
#define fir first
#define sec second
#define pushf push_front
#define pushb push_back
#define popf pop_front
#define popb pop_back
#define mp make_pair
#define all(a) a.begin(), a.end()

#define FOR(i, s, e) for (int i = s; i < e; i++)
#define RFOR(i, s, e) for (int i = e - 1; i >= s; i--)
#define REP(i, n) FOR(i, 0, n)
#define RREP(i, n) RFOR(i, 0, n)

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
#define rev(x) x, vector<x>, greater<x>

const int N = 255;

const int inf = 1e9;

int n, m, num, K;
int g[N][N], sum[N][N];
int dp[4][N];

void rotate() {
	// rotating 90 degrees simply reduces so much cancer.
	int bg[N][N];
	FOR(i, 1, n+1)
		FOR(j, 1, m+1)
			bg[j][n - i + 1] = g[i][j];
	memcpy(g, bg, sizeof(g));
	swap(n, m);
}

int get_sum(int x1, int y1, int x2, int y2) {
	return sum[x2][y2] - sum[x1 - 1][y2] - sum[x2][y1 - 1] + sum[x1 - 1][y1 - 1];
}

int get_len(int x1, int y1, int x2, int y2) {
	return 2 * (x2 - x1 + 1) + 2 * (y2 - y1 + 1);
}

void calc(int dir) {
	memset(sum, 0, sizeof(sum));
	FOR(i, 1, n+1)
		FOR(j, 1, m+1)
			sum[i][j] = g[i][j] + sum[i - 1][j] + sum[i][j - 1] - sum[i - 1][j - 1];

	FOR(i, 1, n+1)
		FOR(j, 1, n+1) {
			int sum = 0;
			for (int k = 1, r = 1; r <= m; r++) {
				sum += get_sum(i, r, j, r);
				while (sum - get_sum(i, k, j, k) >= K && k <= r) {
					sum -= get_sum(i, k, j, k);
					k++;
				}
				if (sum == K) {
					dp[dir][r] = min(dp[dir][r], min(dp[dir][r-1], get_len(i, k, j, r)));
				}
			}
		}
}

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>n>>m>>num>>K;
	REP(i, num) {
		int x, y;
		cin>>x>>y;
		g[x][y]++;
	}
	memset(dp, 60, sizeof(dp));
	REP(i, 4) {
		calc(i);
		rotate();
	}
	int res = inf;
	FOR(i, 1, m) {
		res = min(res, dp[0][i] + dp[2][m - i]);
	}
	FOR(i, 1, n) {
		res = min(res, dp[1][i] + dp[3][n - i]);
		//cerr<<dp[1][i]<<' '<<dp[3][n-i]<<endl;
	}
	if (res >= inf)
		cout<<"NO\n";
	else
		cout<<res<<endl;
	return 0;
}