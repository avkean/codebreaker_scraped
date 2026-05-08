#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<long long> A(N), B(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    for (int i = 0; i < N; i++) cin >> B[i];

    // Step 1: base score
    long long base = 0;
    for (int i = 0; i < N; i++) {
        base += llabs(A[i] - B[i]);
    }

    // Step 2: build intervals
    vector<pair<long long, long long>> v;
    v.reserve(N);

    for (int i = 0; i < N; i++) {
        long long l = min(A[i], B[i]);
        long long r = max(A[i], B[i]);
        v.emplace_back(l, r);
    }

    // Step 3: sort by left endpoint
    sort(v.begin(), v.end());

    // Step 4: find max gap
    long long min_r = v[0].second;
    long long max_gap = 0;

    for (int i = 1; i < N; i++) {
        long long l = v[i].first;
        long long r = v[i].second;

        if (l > min_r) {
            max_gap = max(max_gap, l - min_r);
        }

        min_r = min(min_r, r);
    }

    // Step 5: result
    cout << base + 2 * max_gap << '\n';

    return 0;
}