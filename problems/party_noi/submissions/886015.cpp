#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main() {
  int n,a;
  cin >> n;
  vector<int> happy;
  for(int i=0;i<n;++i) {
    cin >> a;
    happy.push_back(a);
  }
  if(n%2==0) {
    n=n/2;
  } else {
    n=n/2+1;
  }
  sort(happy.begin(),happy.end());
  a=0;
  for(int i=0;i<happy.size();++i) {
    if(happy[i]<0) {
      happy[i] = 0;
    }
  }
  for(int i=1;i<=n;++i) {
    a=happy[happy.size()-i]+a;
  }
  if(a<0) {
    a = 0;
  }
  cout << a;
}