#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int N;
    cin >> N;
    
    vector<int> S(N), E(N);
    for (int i = 0; i < N; i++) cin >> S[i] >> E[i];
    
    // Sort indices by start time
    vector<int> idx(N);
    iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(), [&](int a, int b){
        return S[a] < S[b];
    });
    
    // Min-heap: {end_time, hall_number}
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
    
    vector<int> hall(N);
    int numHalls = 0;
    
    for (int i : idx) {
        if (!pq.empty() && pq.top().first < S[i]) {
            // Reuse this hall
            auto [endTime, h] = pq.top();
            pq.pop();
            hall[i] = h;
            pq.push({E[i], h});
        } else {
            // Need a new hall
            numHalls++;
            hall[i] = numHalls;
            pq.push({E[i], numHalls});
        }
    }
    
    cout << numHalls << "\n";
    for (int i = 0; i < N; i++)
        cout << hall[i] << " \n"[i==N-1];
    
    return 0;
}