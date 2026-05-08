#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;

    vector<long long> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];

    priority_queue<long long, vector<long long>, greater<long long>> minHeap;

    long long current_sum = 0;
    long long answer = 0;

    for (int i = 0; i < N; i++) {

        minHeap.push(A[i]);
        current_sum += A[i];
        int t = K - i;

        if (t < 0) break;

        while ((int)minHeap.size() > t) {
            current_sum -= minHeap.top();
            minHeap.pop();
        }

        answer = max(answer, current_sum);
    }

    cout << answer << "\n";
    return 0;
}