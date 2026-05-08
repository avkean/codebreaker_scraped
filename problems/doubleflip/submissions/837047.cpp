#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    int cost = 0;
    for (int i = 1; i <= n; i++) {
        int x; cin >> x;
        if (i & 1) cost += x;
        else cost -= x;
    }

    if (n == 2) cout << cost << "\n";
    else cout << llabs(cost) << "\n";
}
