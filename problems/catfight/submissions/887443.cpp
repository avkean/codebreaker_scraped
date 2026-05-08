#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
  
  int left = 0, right, N, power, a, max_cats = -1, cur_cats = 0, sum = 0;
  vector<int> cats;
  
  cin >> N >> power;
  
  for (int i = 0; i < N; i++) {
    cin >> a;
    cats.push_back(a);
  }
  
  for (right = 0; right < N; right++) {
    
    sum += cats[right];
    
    while (sum >= power && left <= right) {
      sum -= cats[left];
      left += 1;
    }
    
    cur_cats = right - left + 1;
    max_cats = max(max_cats, cur_cats);
    
  }
  
  cout << max_cats;
}