#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
  
  ios_base::sync_with_stdio(false);
  cin.tie(0);
  cout.tie(0);
  
  int N, characters;
  char last;
  string s;
  
  cin >> N;
  
  cin >> s;
  characters = s.size() - 1;
  last = s[characters];
  
  for (int i = 1; i < N; i++) {
    cin >> s;
    characters = s.size() - 1;
    
    if (s[0] == last) {
      last = s[characters];
    }
    else {
      cout << "No";
      return 0;
    }
  }
  cout << "Yes";
}