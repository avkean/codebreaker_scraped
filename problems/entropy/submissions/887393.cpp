#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
  
  int N, current, K, l, r, a, removed = 0, minimum = 2e63;
  
  cin >> N >> K;
  deque<int> entropy;
  
  if (K >= N) {
    cout << "0";
    return 0;
  }
  
  if (K == N - 1) {
    cout << "0";
    return 0;
  }
  
  if (N == 1) {
    cout << "0";
    return 0;
  }
  
  for (int i = 0; i < N; i++) {
    cin >> a;
    entropy.push_back(a);
  }
  
  for (int i = 0; i <= K; i++) {
    l = i;
    r = N + i - K - 1;
    
    current = entropy[r] - entropy[l];
    minimum = min(current, minimum);
  }
  
  cout << minimum;
}