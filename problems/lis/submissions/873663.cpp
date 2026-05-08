#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0);
  int n;
  cin >> n;
  vector<int> ans;
  for (int i = 0; i < n; ++i) {
    int x;
    cin >> x;
    if (i == 0) {
      ans.push_back(x);
      continue;
    }
    if (x > ans.back()) ans.push_back(x);
    else ans[lower_bound(ans.begin(), ans.end(), x)-ans.begin()] = x;
  }
  cout << ans.size();
}