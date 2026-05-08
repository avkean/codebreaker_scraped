#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() 
{
  int N, a, sum = 0;
  vector<int> bars;
  
  cin >> N;
  for (int i = 0; i < N; i++) {
    cin >> a;
    bars.push_back(a);
  }
  
  sort(bars.begin(), bars.end(), greater<>());
  
  for (int i = 0; i < N / 4; i++) {
    sum += bars[i*4] + bars[i*4+1] + bars[i*4+2];
  }
  
  for (int i = 0; i < N % 4; i++) {
    sum += bars[N-i-1];
  }
  
  cout << sum;
}