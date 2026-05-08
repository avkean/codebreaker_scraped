#include <bits/stdc++.h>
using namespace std;

void dbg_out() { cerr << endl; }
template<typename Head, typename... Tail>
void dbg_out(Head H, Tail... T) { cerr << ' ' << H; dbg_out(T...); }
#define dbg(...) cerr << "(" << #__VA_ARGS__ << "):", dbg_out(__VA_ARGS__)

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
//ll mod = 998244353;
ll inf = 1e18;
const int maxn = 1e6+5;
const ll lg = 20;
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
inline ld gen_random(ld l, ld r) {
    return uniform_real_distribution<ld>(l, r)(rng);
}

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

    int n, q;
	cin >> n >> q;
	string s;
	cin >> s;

	auto op = [&](char g, char &c) {
		if (g == 'H') {
			if (c == '0') c = '+';
			else if (c == '+') c = '0';
			else if (c == '1') c = '-';
			else if (c == '-') c = '1';
		} else if (g == 'X') {
			if (c == '0') c = '1';
			else if (c == '1') c = '0';
		} else if (g == 'Z') {
			if (c == '+') c = '-';
			else if (c == '-') c = '+';
		}
	};

	while (q--) {
		char g;
		int x;
		cin >> g >> x;
		op(g, s[x - 1]);
	}

	cout << s;
}

/*

*/