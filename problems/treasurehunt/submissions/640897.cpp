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


int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n;
	ll p, q, r;
	cin>>n>>p>>q>>r;
	n++;
	vll arr(n);
	arr[0] = 0;
	FOR(i, 1, n) {
	    cin>>arr[i];
	    arr[i] += arr[i-1];
	}
	if(n <= 3) {
	    cout<<"No";
	    return 0;
	}
	int a = 0, b = 1, c = 2, d = 3;
	auto check = [&](int &x, int &y, ll t) {
	   if(arr[y] - arr[x] > t) {
	       x++;
	       return true;
	   }
	   if(arr[y] - arr[x] < t) {
	       y++;
	       return true;
	   }
	   return false;
	};
	while(a < n && b < n && c < n && d < n) {
	    if(check(a, b, p) || check(b, c, q) || check(c, d, r)) {
	        continue;
	    }
	    cout<<"Yes";
	    return 0;
	}
	cout<<"No";
	return 0;
}
