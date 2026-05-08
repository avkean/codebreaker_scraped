#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    cin.tie(0);
    ios_base::sync_with_stdio(0);
	int queries, x, odd = 0, even = 0; cin >> queries;
    string command;
    queue<int> problems;
    for (int i = 0;i<queries;i++) {
        cin >> command;
        if (command == "S") {
            cin >> x;
            problems.push(x);
            if (problems.size()%2 == 1) {
                odd += x;
            } else {
                even += x;
            }
            cout << even << '\n';
        } else {
            odd -= problems.front();
            problems.pop();
            swap(odd, even);
            cout << even << '\n';
        }
    }
}
