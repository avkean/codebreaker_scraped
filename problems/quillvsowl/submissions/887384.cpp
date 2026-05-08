#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <bits/stdc++.h>
using namespace std;
#define ll int
inline void read(ll& x) {
    x = 0;
    char ch = getchar_unlocked();
    while (ch < '0' || ch > '9') ch = getchar_unlocked();
    while (ch >= '0' && ch <= '9' ) {
        x = (x << 3) + (x << 1) + (ch & 15);
        ch = getchar_unlocked();
    }
}
struct wocao{
	ll x, v;
};
int main(){
  ll n, m, k, h, l;
  //cin >> n >> m >> k >> h >> l;
  read(n); read(m); read(k); read(h); read(l);
  ll p[n+1];
  for (ll i = 1; i <= n; ++i) read(p[i]);
  ll lft[m], rgt[m];
  for (ll i = 0; i < m; ++i){
    ll pos;
    read(pos);
    lft[i] = pos-k;
    rgt[i] = pos+k+1;
  }
  static bool r[10000005] = {0};
  for (ll i = 0; i < h; ++i){
    ll num;
    read(num);
    r[num] = 1;
  }
  sort(lft, lft+m); sort(rgt, rgt+m);
  
  ll ans = 0;
  ll idx1 = 0;
  ll idx2 = 0;
  ll curCnt = 0;
  for (ll i = 1; i <= n; ++i){
    ll curPos = p[i];
    while (idx1 < m && lft[idx1] <= curPos){
      curCnt += 1;
      idx1++;
    }
	while (idx2 < m && rgt[idx2] <= curPos){
	  curCnt -= 1;
	  idx2++;
	}
    ll minT = (r[i] ? l : 0);
    if (curCnt > minT) ans++;
  }
  printf("%d", ans);
}