#include <bits/stdc++.h>
using namespace std;

int a[300000];
int s[300000];

int main() {
    int n;
    cin >> n;
    
    for (int i = 0; i < n; i++) {
      cin >> a[i];
    }
    
    sort(a, a+n, greater<int>());
    
    int output = 0;
    
    s[0] = a[0];
    
    for (int i = 0; i < n; i++) {
      output += (a[i] + n >= s[i]);
      s[i+1] = max(s[i], a[i] + i + 1);
    }
    
    //a[i] = current position of driver i
    
    cout << output << endl;
    
    return 0;
}