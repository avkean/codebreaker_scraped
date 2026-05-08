#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define fi first
#define se second
#define pb push_back
#define sz(a) (int) a.size()
#define all(x) (x).begin(), (x).end()
#define rep(i, a, b) for(int i=(int)(a); i<(int)(b); i++)
#define rrep(i, a, b) for(int i=(int)(a); i>=(int)(b); i--)
#define vl vector<int>
#define vpll vector<pair<int, int>>
#define vvl vector<vector<int>>
#define pll pair<int, int>

//r

void _f(){
  int h, w, n; cin >> h >> w >> n;
  vector<pair<int, pll>> v(n);
  rep(i, 0, n){
    cin >> v[i].fi >> v[i].se.fi; v[i].fi--; v[i].se.fi--;
    v[i].se.se=i;
  }
  v.pb({-1, {-1, n}});
  sort(all(v));
  vector<int> dp;
  rep(i, 0, n+1){
    int p=(upper_bound(all(dp), v[i].se.fi)-dp.begin());
    if(p==sz(dp)) dp.pb(v[i].se.fi);
    else dp[p]=v[i].se.fi;
  }
  cout << sz(dp)-1;
} 

int main(){
  int tc = 1;
  // cin >> tc;
  for (int i = 1; i <= tc; i++) {
    // cout << '#' << i << endl;
    _f();
    if (i != tc)
      cout << endl;
  }
}