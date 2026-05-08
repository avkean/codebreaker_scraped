#include <bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i,s,e) for(int i=s;i<=e;i++)
#define pii pair<int,int>
#define fi first
#define se second

signed main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
  int n,l,r,le,ri;
  cin >> n;
  set<pii> s;
  rep(i,1,n) {
    cin >> l >> r;
    vector<pii> to_erase;
    auto it = s.upper_bound({l,0});
    if(it!=s.begin()) it--;
    le = l; ri = r;
    while(it!=s.end()) {
      int a=(*it).fi, b=(*it).se;
      if(a>r) break; 
      if(b<l) {
        it++;
        continue;
      }
      to_erase.push_back({a,b});
      le = min(le, a);
      ri = max(ri,b);
      it++;
    }
    for(auto p : to_erase) s.erase(s.find(p));
    s.insert({le, ri});
    cout << s.size() << "\n";
  }
}