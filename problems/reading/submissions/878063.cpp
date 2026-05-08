#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
  
  ios_base::sync_with_stdio(false);
  cin.tie(0);
  cout.tie(0);
  
  int books = 0, N, W, P, K;
  
  cin >> N >> K;
  
  for (int i = 0; i < N; i++) {
    cin >> W >> P;
    
    if (P <= (K-1)/W) {
      books += 1;
    }
  }
  cout << books;
}