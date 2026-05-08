#include <bits/stdc++.h>
#define int long long 
using namespace std;

string x;

signed main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0); 

    cin >> x;

    for (int i = 0; i < x.size(); i++) {
        if (x[i] == x[i+1]) {
            cout << i+1 << " " << i+2;
            return 0;
        }
        else if (x[i] == x[i+2]) {
            cout << i+1 << " " << i+3;
            return 0;
        }
    }
    cout << "-1 -1";
}