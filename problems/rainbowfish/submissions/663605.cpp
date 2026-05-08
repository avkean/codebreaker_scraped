#include <iostream>
#include <algorithm>
#include <vector>
#include <string.h>
#include <map>
#include <unordered_map>
#include <set>
#include <queue>
#include <stack>
#include <cmath>
#include <climits>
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

int n;
vi graph[1005];
int tank[1005], siz[1005];
vi minn[1005], maxx[1005];


int dfs(int root, int par) {
	int len = graph[root].size();
	siz[root] = 1;
	REP(i, len) {
		if (graph[root][i] == par) {
			continue;
		}
		siz[root] += dfs(graph[root][i], root);
	}
	minn[root].assign(siz[root], n+1);
	maxx[root].assign(siz[root], -1);
	minn[root][0] = maxx[root][0] = tank[root];
	int sum = 1;
	REP(i, len) {
		if (graph[root][i] == par) {
			continue;
		}
		int child = graph[root][i];
		int child_size = siz[child];
		RREP(j, sum) {
			RREP(k, min(child_size, siz[root] - j)) {
				minn[root][j + k + 1] = min(minn[root][j + k + 1], minn[root][j] + minn[child][k]);
				maxx[root][j + k + 1] = max(maxx[root][j + k + 1], maxx[root][j] + maxx[child][k]);
			}
		}
		sum += child_size;
	}
	/*
	cerr << "root: " << root << endl;
	REP(i, siz[root]) {
		cerr << minn[root][i] << " " << maxx[root][i] << endl;
	}
	*/
	return siz[root];
}



int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
    cin >> n;
	REP(i, n) {
		cin >> tank[i];
	}
	REP(i, n-1) {
		int a, b;
		cin >> a >> b;
		graph[a-1].pushb(b-1);
		graph[b-1].pushb(a-1);
	}
	dfs(0, -1);
	vi low(n, n+1), high(n, -1);
	REP(i, n) {
		REP(j, siz[i]) {
			low[j] = min(low[j], minn[i][j]);
			high[j] = max(high[j], maxx[i][j]);
		}
	}
	int q;
	cin >> q;
	REP(i, q) {
		int a, b;
		cin >> a >> b;
		a--;
		if(low[a] <= b && high[a] >= b) {
			cout << "YES" << endl;
		}
		else {
			cout << "NO" << endl;
		}
	}
	return 0;
}