#include <bits/stdc++.h>
#define int long long 
using namespace std;

int a, b, c, d, e;

signed main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0); 
    
    cin >> a >> b >> c >> d;

    e = 2 * d;

    if (a + b + c >= d and a + b + c <= e) {
        cout << "YES";
    }

    else {
        cout << "NO";
    }
}