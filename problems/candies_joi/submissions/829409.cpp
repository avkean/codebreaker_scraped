#include <bits/stdc++.h>
using namespace std;
#define int long long

struct node {
    int val;
    int idx;
    bool operator<(node const& other) const {
        return val < other.val; // max-heap by val
    }
};

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n + 2, -(1LL<<60));
    for (int i = 1; i <= n; i++) cin >> a[i];

    vector<int> L(n + 2), R(n + 2);
    vector<char> dead(n + 2, 0);

    priority_queue<node> pq;

    for (int i = 0; i <= n + 1; i++) {
        L[i] = i - 1;
        R[i] = i + 1;
    }
    L[0] = 0;
    R[n + 1] = n + 1;

    for (int i = 1; i <= n; i++) pq.push({a[i], i});

    int ans = 0;
    int steps = (n + 1) / 2;

    for (int t = 1; t <= steps; t++) {
        while (!pq.empty() && dead[pq.top().idx]) pq.pop();
        auto cur = pq.top(); pq.pop();

        int i = cur.idx;
        int B = cur.val;

        ans += B;
        cout << ans << "\n";

        int l = L[i], r = R[i];
        int A = a[l], C = a[r];
        a[i] = A + C - B;

        pq.push({a[i], i});
        dead[l] = 1;
        dead[r] = 1;

        // splice i over l and r
        L[i] = L[l];
        R[i] = R[r];
        R[L[i]] = i;
        L[R[i]] = i;
    }
}
