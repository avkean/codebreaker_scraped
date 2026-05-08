#include <iostream>
#include <vector>
#include <algorithm>
#include <deque>

using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, k;
    cin >> n >> k;

    vector<int> v(n);
    for (int i = 0; i < n; i++) cin >> v[i];

    sort(v.begin(), v.end());

    int w = n - k; // Number of elements remaining
    // Differences between adjacent elements
    vector<int> diffs;
    for (int i = 0; i < n - 1; i++) {
        diffs.push_back(v[i+1] - v[i]);
    }

    // Deque stores indices of 'diffs' for a sliding window of size w-1
    deque<int> dq;
    int window_size = w - 1;
    ll min_sum = -1;

    for (int i = 0; i < diffs.size(); i++) {
        // Remove indices out of current window [i - window_size + 1, i]
        if (!dq.empty() && dq.front() <= i - window_size) {
            dq.pop_front();
        }

        // Maintain monotonic increasing property for minimum
        while (!dq.empty() && diffs[dq.back()] >= diffs[i]) {
            dq.pop_back();
        }
        dq.push_back(i);

        // When we have a full window of differences (representing w elements)
        if (i >= window_size - 1) {
            int start_idx = i - window_size + 1;
            ll M = v[start_idx + w - 1] - v[start_idx];
            ll m = diffs[dq.front()];
            
            if (min_sum == -1 || (M + m) < min_sum) {
                min_sum = M + m;
            }
        }
    }

    cout << min_sum << endl;

    return 0;
}
