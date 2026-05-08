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

    int n; cin >> n;
    ll k; cin >> k;

    vector<ll> a(n), b(n);
    ll sumb = 0;
    rep(i, 0, n) {
        cin >> a[i] >> b[i];

        if (a[i] < b[i]) swap(a[i], b[i]);
        k -= b[i];
        a[i] -= b[i];
        sumb += b[i];
    }

    if (k <= 0) {
        cout << -1; return 0;
    }
    if (n == 1) {
        if (a[0] < k) cout << a[0] + sumb;
        else cout << sumb;
        return 0;
    }

    int h = n / 2;
    vector<ll> a1, a2;

    for (int mask = 0; mask < (1 << h); mask++) {
        ll sum = 0;
        rep(i, 0, h) {
            if (mask & (1 << i)) {
                sum += a[i];
            }
        }
        a1.push_back(sum);
    }
    for (int mask = 0; mask < (1 << (n - h)); mask++) {
        ll sum = 0;
        rep(i, 0, n - h) {
            if (mask & (1 << i)) {
                sum += a[i + h];
            }
        }
        a2.push_back(sum);
    }

    sort(all(a1));
    sort(all(a2), greater<ll>());

    int cur = 0;
    ll ans = 0;
    for (auto x : a1) {
        while (cur < sz(a2) && x + a2[cur] >= k) {
            cur++;
        }
        if (cur >= sz(a2)) break;

        ans = max(ans, x + a2[cur]);
    }
    cout << ans + sumb;

}
/*
find max sum of a[i] without exceeding k
*/