#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    vector<int> c;
    c.push_back(0);
    int queries, command, x; cin >> queries;
    for (int i = 0;i<queries;i++) {
        cin >> command >> x;
        if (command == 1) {
            c.push_back(x);
        } else {
            if (x > c.size()) {
                cout << 0 << '\n';
            } else {
                cout << c.at(c.size()-x) << '\n';
            }
            c.push_back(c.back());
        }
    }
    cout << c.back();
}
