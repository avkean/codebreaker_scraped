#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

/**
 * Problem: Ducks and Buttons
 * Logic: For each gap between cell i and i+1, we need to send 
 * enough ducks forward to satisfy all buttons from i+1 to n.
 * The number of ducks needed to cross the gap (i, i+1) is 
 * the maximum value of a[j] for all j >= i+1.
 */

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    long long d;
    if (!(cin >> n >> d)) return 0;

    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    // Precompute suffix maximums
    // suffix_max[i] = max(a[i], a[i+1], ..., a[n])
    vector<long long> suffix_max(n + 2, 0);
    for (int i = n; i >= 1; i--) {
        suffix_max[i] = max(a[i], suffix_max[i + 1]);
    }

    long long total_moves = 0;
    // For each segment between cell i and i+1
    for (int i = 1; i < n; i++) {
        // We must move suffix_max[i+1] ducks across this gap
        total_moves += suffix_max[i + 1];
    }

    cout << total_moves << endl;

    return 0;
}
