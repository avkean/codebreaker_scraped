#include <bits/stdc++.h>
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
typedef priority_queue<int, vi, greater<int>> r_pqi;
typedef priority_queue<ll, vll, greater<ll>> r_pqll;
typedef priority_queue<pii, vpii, greater<pii>> r_pqpii;
typedef priority_queue<pll, vpll, greater<pll>> r_pqpll;


int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, q;
	cin>>n>>q;
	vll a(n), b(n);
	multiset<pll> A, B;
	ll sum = 0;
	REP(i, n) {
		cin>>a[i];
		A.insert(mp(a[i], i));
		sum += a[i];
	}
	REP(i, n) {
		cin>>b[i];
		B.insert(mp(b[i], i));
		sum -= b[i];
	}
	if(sum <= 0) {
		cout<<A.begin() -> sec + 1<<endl;
	}
	else {
		cout<<A.rbegin() -> sec + 1<<endl;
	}
	REP(i, q) { 
		int t, x;
		ll v;
		cin>>t>>x>>v;
		x--;
		if(t == 1) {
			A.erase(mp(a[x], x));
			A.insert(mp(v, x));
			sum += v - a[x];
			a[x] = v;
		}
		else {
			B.erase(mp(b[x], x));
			B.insert(mp(v, x));
			sum += b[x] - v;
			b[x] = v;
		}
		if(sum <= 0) {
			cout<<A.begin() -> sec + 1<<endl;
		}
		else {
			cout<<A.rbegin() -> sec + 1<<endl;
		}
	}
    return 0;
}