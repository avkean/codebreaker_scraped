#include <bits/stdc++.h>
#define int long long 
using namespace std;

int a, b, d = 0;
string c;

signed main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0); 
    
    cin >> a;

    vector<int> vec(a);

    for (int i = 0; i < a; i++) {
        cin >> c;
        if (c == "ADD") {
            cin >> b;
            vec.push_back(b);
        }
        else if (c == "UNDO") {
            vec.pop_back();
        }
    }

    for (int i = 0; i < vec.size(); i++) {
        d = d + vec[i];
    }

    cout << d;
}