#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;
#define ppf pop_front
#define ppb pop_back
#define pf push_front
#define pb push_back
#define fr first
#define sc second
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

typedef complex<double> cd;

const double PI = acos(-1.0);

void fft(vector<cd> &a, bool invert) {
  int n = a.size();
  static vector<int> rev;
  static vector<cd> roots{cd(0, 0), cd(1, 0)};
  if (rev.size() != n) {
    int k = __builtin_ctz(n);
    rev.assign(n, 0);
    for (int i = 0; i < n; ++i) rev[i] = (rev[i>>1] >> 1) | ((i&1) << (k-1));
  }
  for (int i = 0; i < n; ++i) if (i < rev[i]) swap(a[i], a[rev[i]]);
  if (roots.size() < n) {
    int k = __builtin_ctz(roots.size());
    roots.resize(n);
    while ((1<<k) < n) {
      double angle = 2 * PI / (1 << (k+1));
      for (int i = 1<<(k-1); i < (1<<k); ++i) {
        roots[2*i] = roots[i];
        double ang = angle * (2*i+1 - (1<<k));
        roots[2*i+1] = cd(cos(ang), sin(ang));
      }
      k++;
    }
  }
  for (int len = 1; len < n; len <<= 1) for (int i = 0; i < n; i += 2*len) for (int j = 0; j < len; ++j) {
    cd u = a[i+j], v = a[i+j+len] * roots[len+j];
    a[i+j] = u + v;
    a[i+j+len] = u - v;
  }
  if (invert) {
    reverse(a.begin()+1, a.end());
    for (int i = 0; i < n; ++i) a[i] /= n;
  }
}

vector<ll> conv(const vector<int> &A, const vector<int> &B, int usefullena) {
  int n = A.size(), m = B.size();
  int convsize = usefullena + m - 1;
  int N = 1;
  while (N < convsize) N <<= 1;
  vector<cd> fa(N), fb(N);
  for (int i = 0; i < usefullena; ++i) fa[i] = cd(A[i], 0);
  for (int i = usefullena; i < N; ++i) fa[i] = cd(0, 0);
  for (int i = 0; i < m; ++i) fb[i] = cd(B[i], 0);
  for (int i = m; i < N; ++i) fb[i] = cd(0, 0);
  fft(fa, 0);
  fft(fb, 0);
  for (int i = 0; i < N; ++i) fa[i] *= fb[i];
  fft(fa, 1);
  vector<ll> res(convsize);
  for (int i = 0; i < convsize; ++i) res[i] = llround(fa[i].real());
  return res;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, m;
  cin >> n >> m;
  vector<int> a(n), b(m);
  for (int i = 0; i < n; ++i) cin >> a[i];
  for (int i = 0; i < m; ++i) cin >> b[i];
  int q;
  cin >> q;
  const int B = 700;
  int blocks = (n + B - 1) / B;
  vector<vector<ll>> blockconv(blocks);
  for (int bi = 0; bi < blocks; ++bi) {
    int s = bi * B;
    int len = min(B, n-s);
    vector<int> revblock(len);
    for (int i = 0; i < len; ++i) revblock[i] = a[s+len-1-i];
    blockconv[bi] = conv(revblock, b, len);
  }
  while (q--) {
    int x, y, l;
    cin >> x >> y >> l;
    ll ans = 0;
    int posa = x, posb = y, rem = l;
    while (rem > 0 && (posa % B) != 0) {
      ans += 1ll*a[posa]*b[posb];
      posa++; posb++; rem--;
    }
    while (rem >= B && (posa % B) == 0) {
      int bi = posa / B;
      int len = min(B, n-posa);
      int idx = posb + len - 1;
      ans += blockconv[bi][idx];
      posa += len;
      posb += len;
      rem -= len;
    }
    while (rem > 0) {
      ans += 1ll*a[posa]* b[posb];
      posa++; posb++; rem--;
    }
    cout << ans << '\n';
  }
}