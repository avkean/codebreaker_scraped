//tq bribritt honestly only yday submissions were ori :)

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;
typedef unsigned int uint;
typedef unsigned long long ull;
#define ppf pop_front
#define ppb pop_back
#define pf push_front
#define pb push_back
#define fr first
#define sc second
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

template <class T>
using Vec = vector<T>;

template <uint MOD>
struct ModInt {
  uint v;
  ModInt(ll x = 0) { set(x % MOD + MOD); }
  ModInt& set(uint x) { v = (x < MOD) ? x : x - MOD; return *this; }
  explicit operator bool() const { return v != 0; }
  ModInt operator-() const { return ModInt() - *this; }
  ModInt operator+(const ModInt& r) const { return ModInt().set(v + r.v); }
  ModInt operator-(const ModInt& r) const { return ModInt().set(v + MOD - r.v); }
  ModInt operator*(const ModInt& r) const { return ModInt().set((ull)v * r.v % MOD); }
  ModInt operator/(const ModInt& r) const { return *this * r.inv(); }
  ModInt& operator+=(const ModInt& r) { return *this = *this + r; }
  ModInt& operator-=(const ModInt& r) { return *this = *this - r; }
  ModInt& operator*=(const ModInt& r) { return *this = *this * r; }
  ModInt& operator/=(const ModInt& r) { return *this = *this / r; }
  bool operator==(const ModInt& r) const { return v == r.v; }
  ModInt pow(ll n) const {
    ModInt base = *this, res = 1;
    while (n) { if (n & 1) res *= base; base *= base; n >>= 1; }
    return res;
  }
  ModInt inv() const { return pow(MOD-2); }
  friend ostream& operator<<(ostream& os, const ModInt& x) {
    return os << x.v;
  }
  static const ModInt G;
};
using Mint = ModInt<998244353>;
template<> const Mint Mint::G = Mint(3);

template <class T>
void nft(bool inverse, Vec<T> &a) {
  int n = a.size(), lg = 0;
  while ((1 << lg) < n) lg++;
  assert((1 << lg) == n);
  static Vec<T> root, iroot;
  while ((int)root.size() <= lg) {
    root.pb(T::G.pow((T(-1).v) / (1 << root.size())));
    iroot.pb(root.back().inv());
  }
  Vec<T> b(n);
  for (int step = 1; step <= lg; ++step) {
    int w = 1 << (lg - step);
    T base = inverse ? iroot[step] : root[step];
    T cur = 1;
    for (int y = 0; y < n / 2; y += w) {
      for (int x = 0; x < w; ++x) {
        T l = a[y<<1 | x];
        T r = cur * a[y<<1 | x | w];
        b[y | x] = l + r;
        b[y | x | n >> 1] = l - r;
      }
      cur *= base;
    }
    swap(a, b);
  }
}

template <class T>
Vec<T> multiply(const Vec<T> &a, const Vec<T> &b) {
  if (a.empty() || b.empty()) return {};
  int n = a.size(), m = b.size();
  if (min(n, m) <= 8) {
    Vec<T> res(n + m - 1);
    for (int i = 0; i < n; ++i) for (int j = 0; j < m; ++j) res[i + j] += a[i] * b[j];
    return res;
  }
  int z = 1;
  while (z < n + m - 1) z <<= 1;
  Vec<T> fa = a, fb = b;
  fa.resize(z);
  fb.resize(z);
  nft(0, fa);
  nft(0, fb);
  for (int i = 0; i < z; ++i) fa[i] *= fb[i];
  nft(1, fa);
  T invz = T(z).inv();
  fa.resize(n + m - 1);
  for (auto &x : fa) x *= invz;
  return fa;
}

template <class T>
struct Poly {
  Vec<T> v;
  Poly(const Vec<T> &a = {}): v(a) { normalize(); }
  void normalize() {
    while (!v.empty() && !v.back()) v.ppb();
  }
  int size() const { return v.size(); }
  T coef(int i) const { return (i < size() ? v[i] : T(0)); }
  Poly operator+(const Poly &r) const {
    int n = max(size(), r.size());
    Vec<T> res(n);
    for (int i = 0; i < n; ++i) res[i] = coef(i) + r.coef(i);
    return res;
  }
  Poly operator-(const Poly &r) const {
    int n = max(size(), r.size());
    Vec<T> res(n);
    for (int i = 0; i < n; ++i) res[i] = coef(i) - r.coef(i);
    return res;
  }
  Poly operator*(const Poly &r) const {
    return multiply(v, r.v);
  }
  Poly operator*(const T& x) const {
    Vec<T> res = v;
    for (auto &e : res) e *= x;
    return res;
  }
  Poly operator/(const T& x) const { return *this * x.inv(); }
  Poly pre(int n) const {
    return Poly(Vec<T>(v.begin(), v.begin() + min(size(), n)));
  }
  Poly rev(int n = -1) const {
    Vec<T> res = v;
    if (n != -1) res.resize(n);
    reverse(res.begin(), res.end());
    return res;
  }
  Poly diff() const {
    Vec<T> res(max(0, size()-1));
    for (int i = 1; i < size(); ++i) res[i-1] = v[i] * i;
    return res;
  }
  Poly inte() const {
    Vec<T> res(size() + 1);
    for (int i = 0; i < size(); ++i) res[i+1] = v[i] / (i+1);
    return res;
  }
  Poly inv(int n) const {
    Poly res({T(1) / v[0]});
    for (int i = 1; i < n; i <<= 1) res = (res * 2 - res * res * pre(2*i)).pre(2*i);
    return res.pre(n);
  }
  Poly operator/(const Poly &r) const {
    if (size() < r.size()) return {};
    int n = size() - r.size() + 1;
    return (rev().pre(n) * r.rev().inv(n)).pre(n).rev(n);
  }
  Poly operator%(const Poly &r) const {
    return *this - (*this / r) * r;
  }
};

static const int MAXN = 2e5+5;
Mint fact[MAXN], invfact[MAXN];

Poly<Mint> binom_poly(int n) {
  Vec<Mint> res(n+1);
  for (int i = 0; i <= n; ++i) res[i] = fact[n] * invfact[i] * invfact[n-i];
  return res;
}

Poly<Mint> shift2_poly(int n) {
  Vec<Mint> res(2*n+1);
  for (int i = 0; i <= n; ++i) res[2*i] = fact[n] * invfact[i] * invfact[n-i];
  return res;
}

Poly<Mint> mono(int n) {
  Vec<Mint> res(n+1);
  res[n] = 1;
  return res;
}

Poly<Mint> build(vector<int> &a, int l, int r) {
  if (r == l+1) return (a[l] == 1e9 ? Poly<Mint>() : Poly<Mint>({1}));
  int m = (l + r) >> 1;
  Poly<Mint> L = build(a, l, m);
  Poly<Mint> R = build(a, m, r);
  R = R * binom_poly(m - l);
  int lx = *min_element(a.begin() + l, a.begin() + m);
  int rx = *min_element(a.begin() + m, a.begin() + r);
  if (lx < rx && rx != 1e9) R = R * mono(rx - lx);
  if (rx < lx && lx != 1e9) L = L * mono(lx - rx);
  return L + R;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  fact[0] = 1;
  for (int i = 1; i < MAXN; ++i) fact[i] = fact[i-1] * i;
  invfact[MAXN-1] = Mint(1) / fact[MAXN-1];
  for (int i = MAXN-1; i > 0; --i) invfact[i-1] = invfact[i] * i;
  string s;
  cin >> s;
  int n = s.size();
  if (n == 1) {
    cout << "0 1 0";
    return 0;
  }
  for (int i = n-1; i >= 0; --i) {
    if (s[i] == '1') s[i] = '0';
    else {
      s[i] = '1';
      break;
    }
  }
  int k = (s[0] == '0' ? n : n-1);
  Poly<Mint> ans = (shift2_poly(k) - mono(k)) / Poly<Mint>({1, -1, 1}) * mono(n - k + 1);
  vector<int> pw(n-1);
  int cur = 0;
  for (int i = 1; i < n; ++i) {
    if (s[i] & 1) {
      int rem = n - 1 - i;
      pw[rem] = (n + cur + (s[i] == s[i-1] ? -1 : 1) - rem) / 2;
    } else pw[n - 1 - i] = 1e9;
    cur += (s[i] == s[i-1] ? 1 : -1);
  }
  Poly<Mint> p = build(pw, 0, n-1);
  int mn = *min_element(pw.begin(), pw.end());
  if (mn != 1e9) {
    p = p * mono(mn);
    Vec<Mint> tmp(2 * p.size());
    for (int i = 0; i < p.size(); ++i) tmp[2 * i + 1] = p.coef(i);
    ans = ans + Poly<Mint>(tmp);
  }
  for (int i = 0; i <= 2 * n; ++i) cout << ans.coef(i).v << ' ';
}