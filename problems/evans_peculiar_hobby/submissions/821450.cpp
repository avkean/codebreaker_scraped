#include <bits/stdc++.h>            
using namespace std;
#define int long long

signed main()
{
  int n;
  int max = 0;
  cin >> n;
  for(int i = 0; i < n; i++){
    int j;
    cin >> j;
    if(j < 0){
      j *= -1;
    }
    if(j > max){
      max = j;
    }
  }
  cout << max;
}