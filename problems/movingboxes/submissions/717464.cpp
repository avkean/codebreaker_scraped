#include <bits/stdc++.h>

using namespace std;
typedef long long int ll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef long double ld;
//#define mp make_pair
#define pb push_back
#define eb emplace_back
#define vi vector<ll>
#define vii vector<pair<int,int>>
#define ti tuple<ll,ll,ll>
#define ff first 
#define ss second
#define rep(i,a,b) for(ll i=(a); i<(b); i++)
#define all(x) x.begin(),x.end()
#define sz(a) ((int) (a).size())
#define nl '\n'
#define cma <<','<<
//ll mod = 1e9+7;
ll inf = 1e18;
const ll maxn = 1e5+5;
ll mod = 998244353;

using i64 = long long;
template<class T>
constexpr T power(T a, i64 b) {
    T res = 1;
    for (; b; b /= 2, a *= a) {
        if (b % 2) {
            res *= a;
        }
    }
    return res;
}

constexpr i64 mul(i64 a, i64 b, i64 p) {
    i64 res = a * b - i64(1.L * a * b / p) * p;
    res %= p;
    if (res < 0) {
        res += p;
    }
    return res;
}

template<int P>
struct MInt {
    int x;
    constexpr MInt() : x{} {}
    constexpr MInt(i64 x) : x{norm(x % getMod())} {}
    
    static int Mod;
    constexpr static int getMod() {
        if (P > 0) {
            return P;
        } else {
            return Mod;
        }
    }
    constexpr static void setMod(int Mod_) {
        Mod = Mod_;
    }
    constexpr int norm(int x) const {
        if (x < 0) {
            x += getMod();
        }
        if (x >= getMod()) {
            x -= getMod();
        }
        return x;
    }
    constexpr int val() const {
        return x;
    }
    explicit constexpr operator int() const {
        return x;
    }
    constexpr MInt operator-() const {
        MInt res;
        res.x = norm(getMod() - x);
        return res;
    }
    constexpr MInt inv() const {
        assert(x != 0);
        return power(*this, getMod() - 2);
    }
    constexpr MInt &operator*=(MInt rhs) & {
        x = 1LL * x * rhs.x % getMod();
        return *this;
    }
    constexpr MInt &operator+=(MInt rhs) & {
        x = norm(x + rhs.x);
        return *this;
    }
    constexpr MInt &operator-=(MInt rhs) & {
        x = norm(x - rhs.x);
        return *this;
    }
    constexpr MInt &operator/=(MInt rhs) & {
        return *this *= rhs.inv();
    }
    friend constexpr MInt operator*(MInt lhs, MInt rhs) {
        MInt res = lhs;
        res *= rhs;
        return res;
    }
    friend constexpr MInt operator+(MInt lhs, MInt rhs) {
        MInt res = lhs;
        res += rhs;
        return res;
    }
    friend constexpr MInt operator-(MInt lhs, MInt rhs) {
        MInt res = lhs;
        res -= rhs;
        return res;
    }
    friend constexpr MInt operator/(MInt lhs, MInt rhs) {
        MInt res = lhs;
        res /= rhs;
        return res;
    }
    friend constexpr std::istream &operator>>(std::istream &is, MInt &a) {
        i64 v;
        is >> v;
        a = MInt(v);
        return is;
    }
    friend constexpr std::ostream &operator<<(std::ostream &os, const MInt &a) {
        return os << a.val();
    }
    friend constexpr bool operator==(MInt lhs, MInt rhs) {
        return lhs.val() == rhs.val();
    }
    friend constexpr bool operator!=(MInt lhs, MInt rhs) {
        return lhs.val() != rhs.val();
    }
};

template<>
int MInt<0>::Mod = 1;

template<int V, int P>
constexpr MInt<P> CInv = MInt<P>(V).inv();

constexpr int P = 1e9+7;
using Z = MInt<P>;

template <typename T>
struct fen{
	int n;
	vector<T> arr;
	
	fen(int n): n(n), arr(n + 5){}
	int L = n + 5;
	void up(ll x, T v) {
		for (; x < L; x += x & -x) arr[x] += v;
	}

	T sum(ll x) {
		T sum = 0;
		for (; x; x -= x & -x) sum += arr[x];
		return sum;
	}

	T range_sum(ll x, ll y){
		return sum(y) - sum(x - 1);
	}
};

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	
	int n, q; 
	cin >> n >> q;
	fen<ll> f(n);
	fen<Z> g(n);  //f is just w[i], entry for g is w[i]*(a[i] - i)
	
	vector<ll> a(n + 1), w(n + 1);
	rep(i, 1, n + 1) cin >> a[i];
	rep(i, 1, n + 1) {
		cin >> w[i];
		f.up(i, w[i]);
		g.up(i, w[i] * (a[i] - i));
	}
	
	// find smallest k s.t. sum of w[l] to w[k] at least half
	auto find_mid = [&](int l, int r) {
		ll s = f.range_sum(l, r);
		ll h = (s + 1) / 2;
		int lo = l - 1;
		int hi = r;
		
		while (hi - lo > 1) {
			int m = (hi + lo) / 2;
			if (f.range_sum(l, m) >= h) {
				hi = m;
			} else {
				lo = m;
			}
		}
		return hi;
	};
	
	while(q--){
		int t; cin >> t;
		if (t == 1) {
			int i, nv; 
			cin >> i >> nv;
			ll diff = nv - w[i];
			
			f.up(i, diff);
			g.up(i, diff * (a[i] - i));
			w[i] = nv;
		} else {
			int l, r;
			cin >> l >> r;
			int k = find_mid(l, r);
			
			Z ans = 0;
			if (l < k) {
				ans += (Z)f.range_sum(l, k - 1) * (a[k] - k) - g.range_sum(l, k - 1);
			}
			if (r > k) {
				ans += (Z)f.range_sum(k + 1, r) * (k - a[k]) + g.range_sum(k + 1, r);
			}
			cout << ans << nl;
		}
	}
	
	

}

/*
3 1
1 2 3
2 3

*/

