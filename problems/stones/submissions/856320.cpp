#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> parent(n);
    vector<long long> balance(n);
    vector<int> childCount(n, 0);

    int root = -1;

    for (int i = 0; i < n; i++) {
        int p;
        long long s;
        cin >> p >> s;

        parent[i] = p;
        balance[i] = s - 1;

        if (p == -1) root = i;
        else childCount[p]++;
    }

    queue<int> q;
    for (int i = 0; i < n; i++) {
        if (childCount[i] == 0) q.push(i);
    }

    long long ans = 0;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        if (parent[u] != -1) {
            ans += llabs(balance[u]);

            balance[parent[u]] += balance[u];

            childCount[parent[u]]--;
            if (childCount[parent[u]] == 0)
                q.push(parent[u]);
        }
    }

    cout << ans << "\n";
}