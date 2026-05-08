#include <bits/stdc++.h>
using namespace std;

long long count_avg_v(const vector<int>& A, int v) {
    long long ans = 0;
    long long pref = 0;

    unordered_map<long long, long long> freq;
    freq.reserve(A.size() * 2);
    freq.max_load_factor(0.7);

    freq[0] = 1; // empty prefix

    for (int x : A) {
        pref += (x - v);     // add D[i]
        ans += freq[pref];   // all earlier same prefix sums form zero-sum subarrays
        freq[pref]++;
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];

    long long ans = 0;
    ans += count_avg_v(A, 1);
    ans += count_avg_v(A, 2);
    ans += count_avg_v(A, 3);

    cout << ans << "\n";
    return 0;
}