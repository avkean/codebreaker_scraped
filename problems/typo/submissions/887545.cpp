#include <iostream>
using namespace std;
#define int long long

signed main() 
{
  
  string S, T;
  int length, count = 0;
  
  cin >> S >> T;
  
  length = size(S);
  
  for (int i = 0; i < length; i++) {
    if (S[i] != T[i]) {
      count += 1;
      
      if (!(S[i] == T[i-1] or S[i] == T[i+1])) {
        cout << "No";
        return 0;
      }
    }
    
  }
  
  if (count % 2 == 1) {
    cout << "No";
  }
  else {
    cout << "Yes";
  }
  
}