#include <bits/stdc++.h>
using namespace std;
int m[400005];
int mod = 1000000007;
int ways(int num){
  if(num == 1){
    return 1;
  }
  else if(num==0){
    return 1;
  }
  else if(num <0){
    return 0;
  }
  if(m[num] == -1){
    m[num] = 0;
    for(int i=1;i<=6; i++){
      m[num] = (m[num] + ways(num -i)) % mod;
    }  
  }
  
  return m[num];
}



int main() 
{
  int TC;
  cin >> TC;
  for(int i=0; i<400005;i++){
    m[i] = -1;
  }
  for(int i=0;i<TC;i++){
    int N,X;
    char S;
    cin >> N >> S >> X;
    int side = S - 65;
    int numeric_index = side * (N-1) + X;
    if(numeric_index == ((N-1) * 4)){
      numeric_index = 0;
    } 
    cout << ways(numeric_index) << endl;
  }
  return 0;
}