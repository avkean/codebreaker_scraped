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

#define FOR(i, s, e) for(int i = s; i < e; i++)
#define RFOR(i, s, e) for(int i = e-1; i >= s; i--)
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

struct line {
	ll m, c;
	line(ll _m = 0, ll _c = -3e18) : m(_m), c(_c) {}
	ll operator ()(ll x) {
		return m * x + c;
	}
};

ll intersect(line a, line b) {
	a.c *= -a.m;
	b.c *= -b.m;
	return ll((double)(b.c - a.c) / (a.m - b.m));
}

signed main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n;
	ll a, b;
	cin>>n;
	vector<line> trees(n);
	REP(i, n) {
		cin>>trees[i].c>>trees[i].m;
	}
	sort(all(trees), [](line x, line y) {
		if(x.m == y.m) {
			return x.c > y.c;
		}
		return x.m < y.m;
	});
	deque<line> dq;
	int ans = 0;
	REP(i, n) {
		while((dq.size() >= 2 && intersect(dq[dq.size()-2], dq.back()) >= intersect(dq.back(), trees[i]))
			|| (!dq.empty() && dq.back().c >= trees[i].c)) {
            dq.popb();
			ans++;
        }
		dq.pushb(trees[i]);
	}
	cout<<ans<<endl;
	return 0;
}
