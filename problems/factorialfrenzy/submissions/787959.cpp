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

using i64 = long long;
template<class T>
constexpr T power(T a, i64 b) {
    T res = 1;
    for (; b; b /= 2, a *= a) if (b % 2) res *= a;
    return res;
}
constexpr i64 mul(i64 a, i64 b, i64 p) {
    i64 res = a * b - i64(1.L * a * b / p) * p;
    res %= p;
    if (res < 0) { res += p; }
    return res;
}

template<int P>
struct MInt {
    int x;
    constexpr MInt() : x{} {}
    constexpr MInt(i64 x) : x{norm(x % getMod())} {}
    static int Mod;
    constexpr static int getMod() { return P > 0 ? P : Mod; }
    constexpr int norm(int x) const {
        if (x < 0) x += getMod();
        if (x >= getMod()) x -= getMod();
        return x;
    }
    constexpr int val() const { return x; }
    constexpr MInt inv() const { return power(*this, getMod() - 2); }
    constexpr MInt &operator*=(MInt r) & { x = 1LL * x * r.x % getMod(); return *this; }
    constexpr MInt &operator+=(MInt r) & { x = norm(x + r.x); return *this; }
    constexpr MInt &operator-=(MInt r) & { x = norm(x - r.x); return *this; }
    friend constexpr MInt operator*(MInt l, MInt r) { return l *= r; }
    friend constexpr MInt operator+(MInt l, MInt r) { return l += r; }
    friend constexpr MInt operator-(MInt l, MInt r) { return l -= r; }
    friend constexpr ostream &operator<<(ostream &os, const MInt &a) { return os << a.val(); }
};

template<> int MInt<0>::Mod = 1;
constexpr int P = 1e9 + 7;
using Z = MInt<P>;

struct Comb {
    int n; vector<Z> _fac, _invfac, _inv;
    Comb() : n{0}, _fac{1}, _invfac{1}, _inv{0} {}
    void init(int m) {
        if (m <= n) return; _fac.resize(m + 1); _invfac.resize(m + 1); _inv.resize(m + 1);
        rep(i, n + 1, m + 1) _fac[i] = _fac[i - 1] * i;
        _invfac[m] = _fac[m].inv();
        for (int i = m; i > n; i--) { 
			_invfac[i - 1] = _invfac[i] * i; 
			_inv[i] = _invfac[i] * _fac[i - 1]; 
		}
        n = m;
    }
    Z fac(int m) { if (m > n) init(2 * m); return _fac[m]; }
    Z invfac(int m) { if (m > n) init(2 * m); return _invfac[m]; }
    Z inv(int m) { if (m > n) init(2 * m); return _inv[m]; }
    Z binom(int n, int m) { 
		if (n < m || m < 0) return 0; 
		return fac(n) * invfac(m) * invfac(n - m); 
	}
} comb;

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

	ll n; cin >> n;
    Z ans = 0;
    
    rep(i, 1, n + 1) rep(j, 1, i + 1) rep(k, 1, j + 1) {
        ans += comb.binom(i, j) * power(Z(k), j) * comb.fac(i - j + k);
    }
    cout << ans;
	

}

/*

*/