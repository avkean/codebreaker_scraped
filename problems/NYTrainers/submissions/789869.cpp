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
ll mod = 998244353;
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

    int n, m;
    cin >> n >> m;

    vector<ll> r(m), s(m), y(m);
    rep(i, 0, m) cin >> r[i];
    rep(i, 0, m) cin >> s[i];
    rep(i, 0, m) cin >> y[i];

    auto check = [&](ll x) {
        vector<pll> v;
        rep(i, 0, m) {
            if (r[i] < x) continue;
            ll d = min(y[i], r[i] - x);
            v.emplace_back(max(0LL, s[i] - d), s[i] + d);
        }

        vector<ll> dp(n + 1, -1);
        dp[0] = 0;
        for (auto& p : v) {
            for (int j = n; j >= 0; j--) {
                if (dp[j] == -1) continue;
                
                int nj = j + p.ff;
                if (nj <= n) {
                    dp[nj] = max(dp[nj], dp[j] + p.ss);
                }
            }
        }

        rep(j, 0, n + 1) {
			if (dp[j] >= n) return true;
		}
		return false;
    };

    ll lo = 0, hi = 2e9 + 5; 
	if (!check(0)) {
		cout << "just cry lah!" << nl;
		return 0;
	}

	while (hi - lo > 1) {
		ll mid = (hi + lo) / 2;
		if (check(mid)) lo = mid;
		else hi = mid;
	}

	cout << lo;

}

/*

*/