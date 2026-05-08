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
#define ff first 
#define ss second
#define rep(i,a,b) for(ll i=(a); i<(b); i++)
#define all(x) x.begin(),x.end()
#define sz(a) ((int) (a).size())
#define nl '\n'
#define cma <<','<<
ll mod = 1e9 + 7;
ll inf = 1e18;
const int maxn = 1e5+5;
const ll lg = 20;
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
// inline ld gen_random(ld l, ld r) {
//     return uniform_real_distribution<ld>(l, r)(rng);
// }

int main(){ 
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n; ll x;
	cin >> n >> x;

	vector<ll> s, v; //special, normal
	rep(i, 0, n) {
		int t; ll c;
		cin >> t >> c;
		if (t == 0) {
			v.pb(c);
		} else {
			s.pb(c);
		}
	}

	sort(all(s));
	sort(all(v));

    vector<ll> pv(sz(v) + 1);
    rep(i, 1, sz(v) + 1) {
        pv[i] = pv[i - 1] + v[i - 1];
    }
    int ans = upper_bound(all(pv), x) - pv.begin() - 1;
	
	// assume buy i + 1 special items
	ll cur = 0; //price of special items
	for (int i = 0; i < sz(s); i++) {
		cur += max(s[i] - i, 0LL);
		if (cur > x) break;
 
		int pos_lo = upper_bound(all(v), i + 1) - v.begin();
        int lo = pos_lo - 1;
        int hi = sz(v);   //can buy all items till idx lo
        while (hi - lo > 1) {
            int m = (hi + lo) / 2;
            ll n_cost = pv[m + 1] - pv[pos_lo] - 1LL * (i + 1) * (m - pos_lo + 1);
            if (n_cost <= x - cur) {
                lo = m;
            } else {
                hi = m;
            }
        }

        ans = max(ans, i + 1 + lo + 1);
	}

    cout << ans;

}
/*


*/