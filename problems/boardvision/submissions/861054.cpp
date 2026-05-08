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

#ifdef _WIN32
#define get_c getchar
#else
#define get_c getchar_unlocked
#endif

inline int read() {
    int x = 0;
    char ch = get_c();
    while (ch < '0' || ch > '9') ch = get_c();
    while (ch >= '0' && ch <= '9'){
		x = (x << 3) + (x << 1) + ch - '0';
		ch = get_c();
	}
    return x;
}

int main(){ 
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n; n = read();

    vector<bool> row(n + 1), col(n + 1), d1(2 * n + 1), d2(2 * n + 1); 
    ll ans = 0;
    rep(i, 0, n){
        int x, y;
        x = read(); y = read();
        x--; y--;

        if (row[x]) ans++;
        if (col[y]) ans++;
        if (d1[x - y + n]) ans++;
        if (d2[x + y]) ans++;
        row[x] = col[y] = d1[x - y + n] = d2[x + y] = true;
    }

    cout << ans;
}
/*



*/