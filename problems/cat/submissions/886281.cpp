#include <bits/stdc++.h>
#include "cat.h"

using namespace std;

std::vector<int> select(int n) {
  vector<pair<int,int>> v, real;
  for(int i = 1; i < n; ++i) {
    v.emplace_back(ask(0,i),i);
  }sort(v.begin(),v.end());
  // for(auto [a,b]: v) cout << '(' << a << ',' << b << ')' << ' '; cout << endl;
  real.emplace_back(abs(n-v.back().first),0);
  for(int i = 0; i < n-1; i += 2) {
    if(v[i+1].first!=v[i].first) {
      while(real.size()<ceil(n/2.0)) {
        real.emplace_back(real[0].first+v[i].first,v[i].second);
        i++;
      }
      break;
    }
    real.emplace_back(n-ask(v[i].second,v.back().second),v[i].second);
    if(real.size()>=ceil(n/2.0)) break;
    if(real[0].first-real[i+1].first<0) real.emplace_back(real[0].first-v[i+1].first,v[i+1].second);
    else real.emplace_back(real[0].first+v[i+1].first,v[i+1].second);
    if(real.size()>=ceil(n/2.0)) break;
  }sort(real.begin(),real.end());
  // for(auto [a,b]: real) cout << '(' << a << ',' << b << ')' << ' '; cout << endl;
  std::vector<int> ans;
  for(auto [a,b]: real) ans.emplace_back(b);
  return ans;
}
