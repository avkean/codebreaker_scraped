#include <bits/stdc++.h>
using namespace std;

template<typename T>
ostream& operator<<(ostream& os, const vector<T>& v) {
    os << "[";
    for (int i = 0; i < v.size(); ++i) os << v[i] << (i == v.size() - 1 ? "" : ", ");
    return os << "]";
}
// void dbg_out() { cerr << endl; }
// template<typename Head, typename... Tail>
// void dbg_out(Head H, Tail... T) { cerr << ' ' << H; dbg_out(T...); }
// #define dbg(...) cerr << "(" << #__VA_ARGS__ << "):", dbg_out(__VA_ARGS__)

typedef long long int ll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef long double ld;
//#define mp make_pair
#define pb push_back
#define eb emplace_back
#define ti tuple<ll,ll,ll>
#define vi vector<int>
#define ff first 
#define ss second
#define rep(i,a,b) for(ll i=(a); i<(b); i++)
#define repd(i,a,b) for(ll i=(a)-1; i!=(b)-1; i--)
#define all(x) x.begin(),x.end()
#define sz(a) ((int) (a).size())
#define me(a, x) memset(a, x, sizeof(a))
#define nl '\n'
#define cma <<','<<
ll mod = 1e9 + 7;
ll inf = 1e18;
const int maxn = 5e5+5;
const ll lg = 20;
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
inline ld gen_random(ld l, ld r) {
    return uniform_real_distribution<ld>(l, r)(rng);
}

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	
	vector<vector<int>> v(26);
	string s, t;
	cin >> s >> t;

	int n = s.size();
	rep(i, 0, n) {
		v[s[i] - 'a'].push_back(i);
	}

	ll ans = 0;
	int cur = n - 1;

	for (char c: t) {
		int x = c - 'a';
		auto it = upper_bound(all(v[x]), cur);
		if (it != v[x].end()) {
			int nxt = *it;
			ans += nxt - cur;
			cur = nxt;
		} else {
			it = lower_bound(all(v[x]), 0);
			if (it == v[x].end()) {
				cout << -1;
				return 0;
			}
			int nxt = *it;
			ans += nxt - cur + n;
			cur = nxt;
		}
	}
	cout << ans;
}

/*

*/