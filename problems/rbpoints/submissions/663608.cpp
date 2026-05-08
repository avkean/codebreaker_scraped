#include <bits/stdc++.h>
using namespace std;
typedef pair<int, int> pii;

int main() {
  ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n; cin >> n; 
  vector<pii> red(n), blue(n);
  for (int i = 0; i < n; ++i) cin >> red[i].first >> red[i].second;
  for (int i = 0; i < n; ++i) cin >> blue[i].first >> blue[i].second;
  sort(red.begin(), red.end());
  sort(blue.begin(), blue.end());
  multiset<int> red_y;
  int idx = 0, count = 0;
  for (int i = 0; i < n; ++i) {
    int bx = blue[i].first, by = blue[i].second;
    while (idx < n && red[idx].first < bx) {
      red_y.insert(red[idx].second);
      ++idx;
    }
    auto it = red_y.lower_bound(by);
    if (it != red_y.begin()) {
      --it;
      red_y.erase(it);
      count++;
    }
  }
  cout << count;
}