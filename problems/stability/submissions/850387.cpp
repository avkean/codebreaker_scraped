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
#define ti tuple<ll,ll,ll,ll>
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

struct fen{
	int n;
	vector<ll> arr;
	
	fen(int n): n(n), arr(n + 5){}
	int L = n + 5;
	void up(ll x, ll v) {
		for (; x < L; x += x & -x) arr[x] = max(arr[x], v);
	}

	ll qry(ll x) {
		ll sum = 0;
		for (; x; x -= x & -x) sum = max(sum, arr[x]);
		return sum;
	}

	// ll qry(ll x, ll y){
	// 	return qry(y) - qry(x - 1);
	// }
};

int main(){ 
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n; cin >> n;
    vector<ll> a(n), b(n);
    vector<ll> v;

    rep(i, 0, n) {
        cin >> a[i]; 
        v.push_back(a[i]);
    }
    rep(i, 0, n) {
        cin >> b[i];
        v.push_back(b[i]);
    }

    sort(all(v));
    v.erase(unique(all(v)), v.end());
    rep(i, 0, n) {
        a[i] = lower_bound(all(v), a[i]) - v.begin() + 1;
        b[i] = lower_bound(all(v), b[i]) - v.begin() + 1;
    }

    fen f(sz(v));
    ll ans = 1;
    f.up(a[0], 1);
    f.up(b[0], 1);

    rep(i, 1, n) {
        ll dpa = f.qry(a[i] - 1) + 1;
        ll dpb = f.qry(b[i] - 1) + 1;
        ans = max({ans, dpa, dpb});

        f.up(a[i], dpa);
        f.up(b[i], dpb);
    }
    
    cout << ans;
}
/*

*/