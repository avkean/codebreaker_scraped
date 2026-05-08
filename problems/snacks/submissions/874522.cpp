#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    // map: value -> count of elements with that value
    map<long long, long long> freq;
    long long total = 0;

    for (int i = 0; i < n; i++) {
        long long a; cin >> a;
        freq[a]++;
        total += a;
    }

    cout << total << '\n';

    while (q--) {
        long long l, r, x;
        cin >> l >> r >> x;

        // find all entries in [l, r]
        auto it_l = freq.lower_bound(l);
        auto it_r = freq.upper_bound(r);

        long long removed_sum = 0, removed_count = 0;
        for (auto it = it_l; it != it_r; ++it) {
            removed_sum   += it->first * it->second;
            removed_count += it->second;
        }

        freq.erase(it_l, it_r);

        total -= removed_sum;
        total += removed_count * x;

        if (removed_count > 0)
            freq[x] += removed_count;

        cout << total << '\n';
    }
}