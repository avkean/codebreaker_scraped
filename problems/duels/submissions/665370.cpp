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

#define FOR1(a) for (ll _ = 0; _ < ll(a); ++_)
#define FOR2(i, a) for (ll i = 0; i < ll(a); ++i)
#define FOR3(i, a, b) for (ll i = a; i < ll(b); ++i)
#define RFOR1(a) for (ll _ = (a)-1; _ >= ll(0); --_)
#define RFOR2(i, a) for (ll i = (a)-1; i >= ll(0); --i)
#define RFOR3(i, a, b) for (ll i = (b)-1; i >= ll(a); --i)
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
typedef priority_queue<int> pqi;
typedef priority_queue<ll> pqll;
typedef priority_queue<pii> pqpii;
typedef priority_queue<pll> pqpll;
#define rev(x) x, vector<x>, greater<x>


int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, m;
	cin>>n>>m;
	vpll arr(n);
	REP(i, n) {
		cin>>arr[i].fir;
	}
	REP(i, n) {
		cin>>arr[i].sec;
	}
	sort(all(arr), [](pll a, pll b) {
		if(a.fir == b.fir) {
			return a.sec > b.sec;
		}
		return a.fir < b.fir;
	});
	ll cur = 1e9, ans = 0;
	vpll res(n);
	REP(i, n) {
		res[i] = mp(max(0ll, arr[i].sec - cur), arr[i].fir);
		ans += arr[i].fir * arr[i].sec;
		cur = min(cur, arr[i].sec);
	}
	sort(all(res), greater<pll>());
	//cur + i < arr[i].sec
	//arr[i].sec - cur > i
	//res[i].fir > i;
	int j = 0;
	ll cnt = 0;
	vll sol(m);
	RREP(i, m) {
		ans -= cnt;
		while(j < n && res[j].fir > i+1) {
			ans -= (res[j].fir - i - 1) * res[j].sec;
			cnt += res[j].sec;
			j++;
		}
		sol[i] = ans;
	}
	REP(i, m) {
		cout<<sol[i]<<' ';
	}
}