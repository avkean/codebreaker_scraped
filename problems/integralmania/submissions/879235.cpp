#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
  ll q;
  cin >> q;
  
  deque <ll> qns;
  ll oddSum = 0, evenSum = 0;
  
  while (q--){
    char op;
    cin >> op;
    if (op == 'S'){
      ll x;
      cin >> x;
      if (qns.size()%2 == 1) evenSum += x;
      else oddSum += x;
      qns.push_back(x);
    }
    else{
      //remove first one
      oddSum -= qns.front();
      qns.pop_front();
      swap(oddSum, evenSum);
    }
    cout << evenSum << "\n";
  }
}