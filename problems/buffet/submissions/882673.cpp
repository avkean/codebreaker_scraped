#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

int main() {
    // Fast I/O for 10^6 inputs
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    ll k;
    if (!(cin >> n >> k)) return 0;

    vector<ll> p1(n), p2(n);
    for (int i = 0; i < n; i++) cin >> p1[i];
    for (int i = 0; i < n; i++) cin >> p2[i];

    // Base Case: Plate 1
    ll prev1 = p1[0];
    ll prev2 = p2[0];

    // Transition for plates 2 to N
    for (int i = 1; i < n; i++) {
        // Calculate current max for both tables
        // Use temporary variables so we don't use updated values mid-calculation
        ll curr1 = max(prev1, prev2 - k) + p1[i];
        ll curr2 = max(prev2, prev1 - k) + p2[i];

        prev1 = curr1;
        prev2 = curr2;
    }

    // The answer is the better of the two final positions
    cout << max(prev1, prev2) << endl;

    return 0;
}
