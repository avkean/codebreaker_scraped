#include <bits/stdc++.h>
using namespace std;
const long long MOD = 676767677;

int main() {
    vector<long long> f;
    for (int i=1;i<=6;i++) {
      f.push_back(0);
    }
    f.push_back(1);
    f.push_back(1);
    long long n;
    cin >> n;
    if (n<=7) {
      cout << f[n];
      return 0;
    } else {
      for (int i=8;i<=n;i++) {
        f.push_back((f[i-6]%MOD+f[i-7]%MOD)%MOD);
      }
    }
    cout << f[n]%MOD;
    return 0;
}