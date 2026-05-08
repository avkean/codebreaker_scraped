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


ll gcd(ll a, ll b) {
    return b ? gcd(b, a % b) : a;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n;
    ll A, B;
	cin>>n>>A>>B;
	ll len = A / gcd(A, B + 1) * B;
    vpll range;
	REP(i, n) {
		ll l, r;
        cin>>l>>r;
		if (r - l + 1 >= len) {
            cout<<len<<endl;
            return 0;
        }
		l %= len;  
		r %= len;
		if (l <= r) {
			range.pushb(mp(l, r));
        }
		else {
			range.pushb(mp(l, len - 1));
			range.pushb(mp(0, r));
        }
	}
    range.pushb(mp(len + 1, 0));
	sort(all(range));
    int sz = range.size();
	ll nl = range[0].fir, nr = range[0].sec, ans = 0;
	FOR(i, 1, sz) {
		if (nr < range[i].fir) {
			ans += nr - nl + 1;
			nl = range[i].fir;
			nr = range[i].sec;
		}
        else {
			nr = max(nr, range[i].sec);
		}
	}
	cout<<ans;
	return 0;   
}