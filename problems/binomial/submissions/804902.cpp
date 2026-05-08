#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll mod = 1000000007;
const ll maxn = 1e7+5;
ll pow(ll a,ll b) {
  a %= mod;
  ll res = 1;
  while (b > 0) {
      if (b & 1)
          res = res * a % mod;
      a = a * a % mod;
      b >>= 1;
  }
  return res;
}

ll N,K;
ll fac[maxn];
int main() {
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> K;
    fac[0] = 1;
    for(ll i=1;i<maxn;i++) fac[i] = (fac[i-1]*i)%mod;
    cout << (((fac[N]*pow(fac[K],mod-2))%mod)*pow(fac[N-K],mod-2))%mod << '\n';
}
