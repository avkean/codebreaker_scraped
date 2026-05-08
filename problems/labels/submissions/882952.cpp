#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

/**
 * Logic:
 * We treat A[1] as x. A[i] = x + PrefixSum[i].
 * To satisfy 1 <= A[i] <= N, x must be such that:
 * x + min_prefix >= 1  => x >= 1 - min_prefix
 * x + max_prefix <= N  => x <= N - max_prefix
 * For a unique x, (1 - min_prefix) must equal (N - max_prefix).
 */

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    if (!(cin >> n)) return 0;

    vector<long long> p(n);
    p[0] = 0;
    long long min_p = 0, max_p = 0;

    for (int i = 1; i < n; i++) {
        int d;
        cin >> d;
        p[i] = p[i - 1] + d;
        if (p[i] < min_p) min_p = p[i];
        if (p[i] > max_p) max_p = p[i];
    }

    // Check if a unique x exists
    if (max_p - min_p == n - 1) {
        long long x = 1 - min_p;
        // Verify boundaries (though max-min check usually suffices)
        if (x + max_p == n) {
            for (int i = 0; i < n; i++) {
                cout << x + p[i] << (i == n - 1 ? "" : " ");
            }
            cout << endl;
            return 0;
        }
    }

    cout << -1 << endl;
    return 0;
}
