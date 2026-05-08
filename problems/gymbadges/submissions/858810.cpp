#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<long long> X(N), L(N);
    for (int i = 0; i < N; i++) cin >> X[i];
    for (int i = 0; i < N; i++) cin >> L[i];

    // Store as {deadline = L[i] + X[i], duration = X[i]}
    vector<pair<long long, long long>> gyms;
    gyms.reserve(N);

    for (int i = 0; i < N; i++) {
        gyms.push_back({L[i] + X[i], X[i]});
    }

    sort(gyms.begin(), gyms.end());

    priority_queue<long long> pq; // max-heap of chosen X
    long long sum = 0;

    for (auto [deadline, x] : gyms) {
        sum += x;
        pq.push(x);

        // If total finished level exceeds deadline, remove the largest X
        if (sum > deadline) {
            sum -= pq.top();
            pq.pop();
        }
    }

    cout << pq.size() << '\n';
    return 0;
}