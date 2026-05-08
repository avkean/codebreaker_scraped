#include <bits/stdc++.h>
using namespace std;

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
ll mod = 998244353;
ll inf = 1e18;
const int maxn = 1e6+5;
const ll lg = 20;
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
inline ld gen_random(ld l, ld r) {
    return uniform_real_distribution<ld>(l, r)(rng);
}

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

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n, k;
    n = read();
    k = read();

    vector<int> h(n), s(n);
    rep(i, 0, n) {
        h[i] = read();
        s[i] = h[i];
    }

    auto print = [&]() {
        for (auto i : h) cout << i << " ";
        exit(0);
    };

    if (k == 1) print();

    sort(all(s));

    int p = -1;
    rep(i, 0, n) {
        if (h[i] != s[i]) {
            p = i; 
            break;
        }
    }
    if (p == -1) {
        rep(i, 0, n) cout << h[i] << " ";
        return 0;
    }

    int q = n - 1;
    while (h[q] != s[p]) q--;
    swap(h[p], h[q]);

    if (k == 2) print();

    rep(i, p + 1, q) {
        if (h[i] > h[q]) {
            swap(h[i], h[q]);
            print();
        }
    }

    int lo = 2e9;
    rep(i, q + 1, n) lo = min(lo, h[i]);

    if (lo < h[q]) {
        for (int i = n - 1; i > q; i--) {
            if (h[i] == lo) {
                swap(h[i], h[q]);
                print();
            }
        }
    }

    print();

}

/*

*/