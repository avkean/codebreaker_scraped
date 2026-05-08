#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
  
  int N, a, b, total = 0;
  cin >> N;
  
  map<int, priority_queue<int, vector<int>, greater<int>>> merge;
  vector<int> levels(2000050, 0);
  
  
  
  for (int i = 0; i < N; i++) {
    
    cin >> a >> b;
    merge[a].push(b);

    levels[a] += 1;
  }
  
  for(int i = 0; i < 2000050; i++) {
    
    while (levels[i] > 1) {
      a = merge[i].top();
      merge[i].pop();
      
      b = merge[i].top();
      merge[i].pop();
      
      total += a+b;
      merge[i+1].push(a+b);
      levels[i] -= 2;
      levels[i+1] += 1;
    }
  }
  
  cout << total;
}