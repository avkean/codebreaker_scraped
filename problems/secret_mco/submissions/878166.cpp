//lps
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <bits/stdc++.h>
using namespace std;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0);
  int n;
  cin >> n;
  vector<int> a(n), b(n);
  for (int i = 0; i < n; ++i) cin >> a[i];
  for (int i = 0; i < n; ++i) cin >> b[i];
  if (n == 1) {
    if (a[0] == b[0]) cout << "YES";
    else cout << "NO";
    return 0;
  }
  vector<int> lps(n, 0);
  int len = 0, i = 1;
  while (i < n) {
    if (a[i] == a[len]) {
      len++;
      lps[i] = len;
      i++;
    } else {
      if (len != 0) len = lps[len-1];
      else {
        lps[i] = 0;
        i++;
      }
    }
  }
  i = 0;
  int j = 0;
  bool found = 0;
  while (i < 2*n-1) {
    if (b[i%n] == a[j]) {
      j++;
      i++;
    }
    if (j == n) {
      found = 1;
      break;
    } else if (i < 2*n-1 && b[i%n] != a[j]) {
      if (j != 0) j = lps[j-1];
      else i++;
    }
  }
  cout << (found ? "YES" : "NO");
}