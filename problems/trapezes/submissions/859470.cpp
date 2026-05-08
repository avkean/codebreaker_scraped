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

    ll n, l, t;
    cin >> n >> l >> t;
    
    vector<ll> a(n + 1);
    rep(i, 1, n + 1) cin >> a[i];

    ll ans = l - 1; //build 0 towers
    unordered_map<int, int> mp;

    rep(i, 1, n + 1) { //build i towers
        if (t * i >= ans) break;

        //if height is h. can clear in <= i towers?
        auto check = [&](ll h) {
            ll cnt = 0;
            ll cur = 0;

            while (cur + h < l) {
                auto it = upper_bound(all(a), cur + h);
                it--;
                if (*it == cur) {
                    return n + 1;
                } else {
                    cur = *it;
                    cnt++;
                }
            }

            return cnt;
        };  

        ll hi = l, lo = 0;
        while (hi - lo > 1) {
            ll m = (hi + lo) / 2;
            if (!mp.count(m)) {
                mp[m] = check(m);
            }

            if (mp[m] <= i) {
                hi = m;
            } else {
                lo = m;
            }
        }

        ans = min(ans, t * i + hi - 1);
    }
    cout << ans;


}
/*

*/