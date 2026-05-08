#include <bits/stdc++.h>
using namespace std;

int main() {
  
  unsigned long long N, power;
  int expo = 0, bills = 0;
  
  cin >> N;
  
  power = 1;
  while ((power * 2) <= N && expo < 63) {
    expo += 1;
    power = power * 2;
  }
  
  
  while (expo >= 0) {
    
    if (power <= N) {
      bills += 1;
      N -= power;
      
    }
    expo -= 1;
    power = power/2;
  }
  
  cout << bills << "\n";
}