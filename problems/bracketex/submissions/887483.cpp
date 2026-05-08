#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() 
{
  int N, size = 0;
  string input;
  char current;
  deque<char> open;
  
  cin >> N >> input;

  
  for (int i = 0; i < N; i++) {
    current = input[i];
    
    if (current == '(') {
      open.push_back(')');
      size += 1;
    }
    else if (current == '{') {
      open.push_back('}');
      size += 1;
    }
    else if (current == '[') {
      open.push_back(']');
      size += 1;
    }
    
    else {
      
      if (open.empty()) {
        cout << "Invalid";
        return 0;
      }
      
      if (current == open[size - 1]) {
        size -= 1;
        open.pop_back();
      }
      
      else {
        cout << "Invalid";
        return 0;
      }
      
    }
  }
  
  if (open.empty()) {
    cout << "Valid";
  }
  else {
    cout << "Invalid";
  }
}