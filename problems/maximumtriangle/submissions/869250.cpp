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
// ll mod = 1e9 + 7;
ll mod = 998244353;
ll inf = 1e18;
const int maxn = 1e5+5;
const ll lg = 20;
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
// inline ld gen_random(ld l, ld r) {
//     return uniform_real_distribution<ld>(l, r)(rng);
// }

struct cht {
    vector<ll>& pre;
    vector<ll>& apre;
    vector<int> hull;

    cht(vector<ll>& pre_, vector<ll>& apre_) : pre(pre_), apre(apre_) {}

    ll dy(int x, int y) {
        return apre[x] * x - pre[x] - (apre[y] * y - pre[y]);
    }
    bool bad(int x, int y, int z) {
        return dy(y, x) * (z - y) <= dy(z, y) * (y - x);
    }
    ll eval(int r, int k) {
        return pre[r] - pre[k] - (apre[r] - apre[k]) * k;
    }
    ll query(int r) {
        int s = 0;
        int e = hull.size() - 1;

        while (s < e) {
            int m = (s + e) / 2;
            if (dy(hull[m + 1], hull[m]) >= apre[r] * (hull[m + 1] - hull[m])) {
                s = m + 1;
            } else {
                e = m;
            }
        }

        return eval(r, hull[s]);
    }

    void add(int i) {
        while (hull.size() > 1 && bad(hull[hull.size() - 2], hull.back(), i)) {
            hull.pop_back();
        }
        hull.push_back(i);
    }
};


int main(){ 
    ios::sync_with_stdio(0);
    cin.tie(0);

	int n;
    cin >> n;

    vector<ll> a(n + 1), pre(n + 1), apre(n + 1);

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        apre[i] = apre[i - 1] + a[i];
        pre[i] = pre[i - 1] + a[i] * i;
    }

    cht hull(pre, apre);
    hull.hull.reserve(n + 1);
    hull.add(0);

    ll ans = 0;

    for (int i = 1; i <= n; i++) {
        ans = max(ans, hull.query(i));
        hull.add(i);
    }

    cout << ans;
}
/*


*/