#include<bits/stdc++.h>
using namespace std;

int main() {
    
    int N, K;
    cin >> N >> K;

    vector<long long> T(N);
    for (int i = 0; i < N; ++i) {
        cin >> T[i];
    }

priority_queue<long long> pq;
    long long cs = 0;
    long long maxs = 0;

    int i = 0;
    while (i < K && i < N) {
        pq.push(T[i]);
        i++;
    }

        while (!pq.empty()) {
        long long top = pq.top();
        pq.pop();
        
        cs += top;
        maxs = max(maxs, cs);

        if (i < N) {
            pq.push(T[i]);
            i++;
        }
    }

    cout << maxs << endl;

    return 0;
}