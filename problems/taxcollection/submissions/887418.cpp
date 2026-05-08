#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
  
  int N, a, counter = 0, total = 0;
  vector<int> money, lock;
  deque<int> moveable;
  
  cin >> N;
  
  for (int i = 0; i < N; i++) {
    cin >> a;
    money.push_back(a);
  }
  
  for (int i = 0; i < N; i++) {
    cin >> a;
    lock.push_back(a);
  }
  
  for (int i = 0; i < N; i++) {
    if (lock[i] == 1) {
      moveable.push_back(money[i]);
      counter += 1;
    }
  }
  
  sort(moveable.begin(), moveable.end(), greater<>());
  
  for (int i = 0; i < N; i++) {
    if (lock[i] == 1) {
      if (counter > 0) {
        money[i] = moveable[0];
        moveable.pop_front();
        counter -= 1;
      }
    }
  }
  
  for (int i = 0; i < N; i++) {
    total += money[i] * (N-i);
  }
  cout << total;
}