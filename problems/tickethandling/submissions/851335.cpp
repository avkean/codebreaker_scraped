#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    queue<int> t1;
    queue<int> t2;
    int queries, command, type, id; cin >> queries;
    for (int i = 0;i<queries;i++) {
        cin >> command;
        if (command == 1) {
            cin >> type >> id;
            if (type == 1) {
                t1.push(id);
            } else {
                t2.push(id);
            }
        } else {
            if (!t2.empty()) {
                cout << t2.front() << '\n';
                t2.pop();
            } else if (!t1.empty()) {
                cout << t1.front() << '\n';
                t1.pop();
            } else {
                cout << -1 << '\n';
            }
        }
    }
}