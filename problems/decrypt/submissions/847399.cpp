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

int main(){ 
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n; cin >> n;
    string m; cin >> m;

    vector<int> d(n);
    rep(i, 0, n) {
        d[i] = m[i] - '0';
    }

    vector<int> pref(n + 1);
    rep(i, 1, n + 1) {
        pref[i] = (pref[i - 1] + d[i - 1]) % 10; 
    }

    ll b = n + 2;
    vector<ll> rank(n + 2), nxt(n + 2, n + 2), fdig(n + 2);
    vector<int> bst(10, -1);

    bst[pref[n]] = n + 1;

    for (int i = n; i >= 1; i--) {
        int a = pref[i - 1];

        for (int dig = 9; dig >= 0; dig--) {
            int r = (a + dig) % 10;
            int t = bst[r];
            if (t != -1) {
                fdig[i] = dig;
                nxt[i] = t;
                rank[i] = b * dig + rank[t] + 1;
                break;
            }
        }

        int r0 = pref[i - 1];
        int cur = bst[r0];
        if (cur == -1 || rank[i] > rank[cur]) bst[r0] = i;

    }

    string ans;
    for (int pos = 1; pos < n + 1; pos = nxt[pos]) {
        ans.pb('0' + fdig[pos]);
    }
    cout << ans;

}
/*

*/