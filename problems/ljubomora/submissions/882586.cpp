#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

bool can_divide(ll max_marbles, ll n, const vector<int>& colors) {
    if (max_marbles == 0) return false;
    ll children_needed = 0;
    for (int count : colors) {
        // Ceiling division: ceil(count / max_marbles)
        children_needed += (count + max_marbles - 1) / max_marbles;
        if (children_needed > n) return false; // Early exit
    }
    return children_needed <= n;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    ll n;
    int m;
    cin >> n >> m;

    vector<int> colors(m);
    int max_val = 0;
    for (int i = 0; i < m; i++) {
        cin >> colors[i];
        if (colors[i] > max_val) max_val = colors[i];
    }

    // Binary search for the minimum envy level
    int low = 1, high = max_val;
    int ans = max_val;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (can_divide(mid, n, colors)) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    cout << ans << endl;

    return 0;
}
