#include <bits/stdc++.h>
using namespace std;

template<typename T>
ostream& operator<<(ostream& os, const vector<T>& v) {
    os << "[";
    for (int i = 0; i < v.size(); ++i) os << v[i] << (i == v.size() - 1 ? "" : ", ");
    return os << "]";
}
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
ll mod = 1e9 + 7;
ll inf = 1e18;
const int maxn = 5e5+5;
const ll lg = 20;
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
// inline ld gen_random(ld l, ld r) {
//     return uniform_real_distribution<ld>(l, r)(rng);
// }

int main(){ 
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, k;
    cin >> n >> k;
	if (k >= n) {
		cout << 0;
		return 0;
	}
    vector<ll> a(n + 1);
    rep(i, 1, n + 1) {
        cin >> a[i];
    }
    sort(a.begin() + 1, a.end());

    vector<ll> p(n + 1);
    rep(i, 1, n + 1) {
        p[i] = p[i - 1] + a[i];
    }

    auto cost = [&](int l, int r) {
        int m = (l + r) / 2;
        return a[m] * (m - l + 1) - (p[m] - p[l - 1]) + (p[r] - p[m]) - a[m] * (r - m);
    };

    vector dp(k + 1, vector<ll>(n + 1, inf));
    dp[0][0] = 0;

    auto dnc = [&](auto self, int x, int l, int r, int optl, int optr) -> void{
        if (l > r) return;

        int m = (l + r) / 2; 
        pll best = {inf, -1};

        int st = max(1, optl);
        int ed = min(m, optr);

        for (int j = st; j <= ed; j++) {
            ll val = dp[x - 1][j - 1] + cost(j, m);
            if (val < best.ff) {
                best = {val, j};
            }
        }

        dp[x][m] = best.ff;
        int opt = best.ss;

        self(self, x, l, m - 1, optl, opt);
        self(self, x, m + 1, r, opt, optr);
    };

    rep(i, 1, k + 1) {
        dnc(dnc, i, i, n, 1, n);
    }

    cout << dp[k][n];

}
/*
dp(x)(j) = min cost to make first j bars using at most x distinct
dp(x)(j) = min(i < j)  dp(x - 1)(i - 1) + cost(i, j)


*/