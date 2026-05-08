#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n, q, m;
    cin >> n >> q >> m;

    set<int> possibilities;
    for(int i = 0; i < n; i++) {
        int a; cin >> a;
        possibilities.insert(a);
    }

    for(int j = 0; j < q; j++) {
        int b; cin >> b;
        set<int> newPossibilities;
        
        for(int x : possibilities) {
            newPossibilities.insert((x + b) % m);
            int pos2 = (x - b) % m;
            if(pos2 < 0) pos2 += m;
            newPossibilities.insert(pos2);
        }
        
        possibilities = newPossibilities;
    }
    
    cout << possibilities.size() << "\n";
}