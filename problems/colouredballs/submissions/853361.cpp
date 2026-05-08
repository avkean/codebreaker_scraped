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

    int n, c;
    cin >> n >> c;

    vector<int> a(n);
    vector<vector<int>> col(n + 1);
    rep(i, 0, n) {
        cin >> a[i];
        col[a[i]].pb(i);
    }

    vector<uint64_t> h(n);

    rep(i, 1, n + 1) {
        if (col[i].empty()) continue;
        
        int s = sz(col[i]);
        uint64_t sum = 0;
        rep(j, 0, s - 1) {
            h[col[i][j]] = rng();
            sum += h[col[i][j]];
        }
        h[col[i][s - 1]] = -sum;
    }

    vector<uint64_t> p(n + 1, 0);
	rep(i, 0, n) {
		p[i + 1] = p[i] + h[i];
	}
    sort(all(p));

    ll ans = 0, cnt = 1;
    rep(i, 1, n + 1) {
        if (p[i] == p[i - 1]) cnt ++;
        else {
            ans += cnt * (cnt - 1) / 2;
            cnt = 1;
        }
    }
    ans += cnt * (cnt - 1) / 2;
    cout << ans;

}
/*

*/