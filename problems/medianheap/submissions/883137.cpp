#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    priority_queue<int> low;
    priority_queue<int, vector<int>, greater<int>> high;

    auto rebalance = [&]() {
        while (low.size() < high.size()) {
            low.push(high.top());
            high.pop();
        }
        while (low.size() > high.size() + 1) {
            high.push(low.top());
            low.pop();
        }
    };

    for (int i = 0; i < N; i++) {
        string op;
        cin >> op;

        if (op == "PUSH") {
            int x;
            cin >> x;

            if (low.empty() || x <= low.top()) low.push(x);
            else high.push(x);

            rebalance();
        } else {
            if (!low.empty()) low.pop();
            rebalance();
        }
    }

    vector<int> ans;

    while (!low.empty()) {
        ans.push_back(low.top());
        low.pop();
    }

    while (!high.empty()) {
        ans.push_back(high.top());
        high.pop();
    }

    sort(ans.begin(), ans.end());

    for (int i = 0; i < (int)ans.size(); i++) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';

    return 0;
}