#include <bits/stdc++.h>
using namespace std;
 
int main() {
    long long t;
    cin >> t;
    while (t--) {
      long long x, y;
      cin >> y >> x;
      if (y>=x) {
        if (y%2==0) {
          cout << y*y-x+1 << '\n';
        } else if (y%2==1) {
          cout << (y-1)*(y-1)+x << '\n';
        }
      } else if (y<x) {
        if (x%2==1) {
          cout << x*x-y+1 << '\n';
        } else if (x%2==0) {
          cout << (x-1)*(x-1)+y << '\n';
        }
      }
    }
    return 0;
}