#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool can_cross(int max_val, int n, int k, const vector<int>& pebbles) {
    int current_pos = 0; // Starting shore
    
    while (current_pos + k <= n) {
        // Try to find the furthest reachable pebble with candies <= max_val
        bool jumped = false;
        // Check from current_pos + k down to current_pos + 1
        for (int next_pos = current_pos + k; next_pos > current_pos; --next_pos) {
            if (pebbles[next_pos - 1] <= max_val) {
                current_pos = next_pos;
                jumped = true;
                break;
            }
        }
        // If no pebble in range is safe, we can't cross with this max_val
        if (!jumped) return false;
    }
    
    // If we can reach a point where the next jump hits the other shore
    return true;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, k;
    if (!(cin >> n >> k)) return 0;

    vector<int> pebbles(n);
    int low = 2e9, high = 0;
    for (int i = 0; i < n; i++) {
        cin >> pebbles[i];
        low = min(low, pebbles[i]);
        high = max(high, pebbles[i]);
    }

    // Edge case: if we can jump directly from shore to shore
    if (k > n) {
        cout << 0 << endl;
        return 0;
    }

    int ans = high;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (can_cross(mid, n, k, pebbles)) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    cout << ans << endl;

    return 0;
}
