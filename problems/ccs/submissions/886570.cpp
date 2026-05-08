#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    
    int N, Q;
    cin >> N >> Q;
    
    set<int> sleeping;
    
    for (int qi = 0; qi < Q; ++qi) {
        string action;
        cin >> action;
        
        if (action == "TRANSMIT") {
            int x, y;
            cin >> x >> y;
            
            auto it = sleeping.lower_bound(x);
            if (it != sleeping.end() && *it <= y) {
                cout << "NO\n";
            } else {
                cout << "YES\n";
            }
        }
        else if (action == "SLEEP") {
            int x;
            cin >> x;
            sleeping.insert(x);
        }
        else if (action == "WAKE") {
            int x;
            cin >> x;
            sleeping.erase(x);
        }
    }
    
    return 0;
}