#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<tuple<int,int,int>> lectures; // (start, end, index)
    for (int i = 0; i < N; i++) {
        int s, e;
        cin >> s >> e;
        lectures.emplace_back(s, e, i);
    }

    // Sort by start time
    sort(lectures.begin(), lectures.end());

    // Min-heap: (end_time, hall_number)
    priority_queue<
        pair<int,int>,
        vector<pair<int,int>>,
        greater<pair<int,int>>
    > pq;

    vector<int> hall(N);
    int hall_count = 0;

    for (auto &[s, e, idx] : lectures) {
        if (!pq.empty() && pq.top().first < s) {
            // Reuse hall
            auto [end_time, h] = pq.top();
            pq.pop();
            hall[idx] = h;
            pq.push({e, h});
        } else {
            // New hall
            hall_count++;
            hall[idx] = hall_count;
            pq.push({e, hall_count});
        }
    }

    // Output
    cout << hall_count << "\n";
    for (int i = 0; i < N; i++) {
        cout << hall[i] << " ";
    }
    cout << "\n";

    return 0;
}