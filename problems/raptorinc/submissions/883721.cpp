#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
int n, x; cin >> n >> x;
int c[n];
int sum = 0;
    
    for(int i = 0; i < n; i++) {
        cin >> c[i];
        sum += c[i];
    }
    if(sum <= x) {
    cout << "Yes";
    }
    else {
    cout << "No";
    }
}