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

    int hi = 5e8 + 1;
    int n, m, h;
    cin >> n >> m >> h;

    vector<vector<pii>> adj(n);
    for (int i = 0; i < n - 1; i++) {
        rep(k, 0, h) {
            int j, d;
            cin >> j >> d;
            if (j <= i) continue;
            adj[i].emplace_back(j, d);
        }
    }

    vector dp(n, vector<int>(m + 1));
    dp[0][0] = 1;
    rep(i, 0, n - 1) {
        rep(j, 0, m) {
            if (j > 0) {
                dp[i][j] += dp[i][j - 1];
                dp[i][j] = min(dp[i][j], hi);
            }
            if (dp[i][j] == 0) continue;
            for (auto [v, d] : adj[i]) {
                if (j + d <= m) {
                    dp[v][j + d] += dp[i][j];
                    dp[v][j + d] = min(dp[v][j + d], hi);
                }
            }
        }
    }
    rep(i, 0, m) {
        cout << dp[n - 1][i] << " ";
    }

}
/*

*/