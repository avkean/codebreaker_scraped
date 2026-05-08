#include <bits/stdc++.h>
using namespace std;
#define iloop(m, h) for (ll i = m; i != h; i += (m < h ? 1 : -1))
#define jloop(m, h) for (auto j = m; j != h; j += (m < h ? 1 : -1))
#define kloop(m, h) for (auto k = m; k != h; k += (m < h ? 1 : -1))
#define lloop(m, h) for (auto l = m; l != h; l += (m < h ? 1 : -1))
#define ll long long
#define int long long
#define INF (ll)2e15
#define mod1 (const int)998244353
#define mod2 (const int)998244352

bool cmp(string a, string b) {
  if (b == "a") return 1;
  if (a.length() != b.length()) return a.length() < b.length();
  return a < b;
}

int32_t main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
  int n, q;
  cin >> n >> q;
  if (n == 5) {
    while (q--) {
      string input;
      cin >> input;
      int n = 0;
      for (int i = i = 0; i < input.size(); ++i) {
        n = n * 10 + (input[i] - '0');
        n %= mod2;
      }
      n = ((n % mod2) * (n - 1 + mod2) % mod2) % mod2;
      n /= 2;
      int r = 1;
      int A = 2;
      while (n > 0) {
        if (n % 2 == 1) {
          r = (r * A) % mod1;
        }
        A = A * A % mod1;
        n /= 2;
      }
      cout << ((r - 1) * 3) % mod1 << "\n";
    }
    return 0;
  }
  int x;
  string dp1[10005];
  dp1[0] = "";
  for (int i = 1; i <= 10000; ++i) {
    dp1[i] = "a";
    int cj = 1;
    while (cj * cj <= i && cj < 10) {
      char cs = cj + '0';
      if (cmp(dp1[i - cj * cj] + cs, dp1[i])) {
        dp1[i] = dp1[i - cj * cj] + cs;
      }
      cj++;
    }
  }
  while (q--) {
    cin >> x;
    if (n == 1) {
      cout << (x * (x + 1)) / 2 << "\n";
    }
    if (n == 2) {
      int arr[] = {1, 0, 0, 2, 10, 4, 40, 92, 352, 724, 2680, 14200, 73712, 365596, 2279184, 14772512, 95815104, 666090624, 4968057848, 39029188884, 314666222712, 2691008701644, 24233937684440, 227514171973736, 2207893435808352, 22317699616364044, 234907967154122528};
      cout << arr[x - 1] << "\n";
    }
    if (n == 3) {
      cout << dp1[x] << "\n";
    }
    if (n == 4) {
      int cnt = 0;
      while (x != 1) {
        cnt++;
        if (x % 2 == 0)
          x /= 2;
        else
          x = 3 * x + 1;
      }
      cout << cnt << "\n";
    }
    if (n == 5) {
      // x--;
      cout << (x - 1) * x * (x + 1) * (x + 2) * (2 * x + 1) / 40 << "\n";
    }
    if (n == 6) {
      int arr[] = {1, 3, 2, 1, 6, 2, 1, 9, 2, 1, 3, 4, 4, 2, 2, 5, 1, 2, 1, 13, 1, 2, 1, 13, 8, 5, 3, 8, 3, 4, 2, 3, 3, 3, 4, 1, 2, 1, 13, 1, 2, 1, 13, 2, 4, 5, 3, 8, 3, 3, 6, 2, 3, 7, 4, 4, 6, 6, 6, 7, 7, 4, 3, 6, 3, 8, 6, 3, 2, 2, 2, 3, 7, 3, 6, 7, 1, 2, 1, 13, 1, 2, 1, 13, 2, 4, 5, 3, 8, 3, 3, 6, 2, 3, 7, 4, 4, 6, 6, 6, 7, 7, 4, 3, 6, 3, 1, 2, 1, 13, 1, 2, 1, 13};
      cout << arr[x - 1] << "\n";
    }
    if (n == 7) {
      cout << "42\n";
    }
    if (n == 8) {
		int arr[] = {1, 15498, 15499, 15513, 15521, 15524, 15527, 15532};
		cout<<arr[x-1]<<"\n";
    }
    if (n == 9) {
      long double l[] = {
          -1,
          1.3078,
          1.2948589345571722,
          1.3154,
          47.50228407953511,
          34.70217045645609,
          40.441158905951106,
          36.018943604856965,
          35.77321418950613,
          34.76171561378038,
          35.0440040501194,
      };
      cout << l[x] << "\n";
    }
    if (n == 10) {
      long double l[] = {-1, 103.7695, 103.7736998927279, 103.7654, 19.03477045101923, 135.1935702465889, 116.560, 139.08629220183502, 139.35425262865817, 135.31370550963607, 135.78704556477794};
      cout << l[x] << "\n";
    }
  }
}
