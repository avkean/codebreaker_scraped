#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
  
  int N, highest = 0, chigh = 0, value;
  string line;
  char current;
  cin >> N >> line;
  
  for (int i = 0; i < N; i++) {
    current = line[i];
    
    if (current == 'M') {
      chigh -= 2;
    }
    else {
      
      value = current - '0';
      chigh += value;
      
    }
    
    if (chigh < 0) {
      chigh = 0;
    }
    
    else {
      highest = max(highest, chigh);
    }
  }
  cout << highest;
}