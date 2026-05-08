#include <bits/stdc++.h>
using namespace std;

int main() {
    int K;
    cin >> K;

    const int INF = 1e9;
    vector<int> dist(K, INF);
    vector<bool> inQueue(K, false);
    queue<int> q;

    // Initialize with digits 1–9
    for (int d = 1; d <= 9; d++) {
        int r = d % K;
        if (dist[r] > d) {
            dist[r] = d;
            q.push(r);
            inQueue[r] = true;
        }
    }

    while (!q.empty()) {
        int r = q.front();
        q.pop();
        inQueue[r] = false;

        for (int d = 0; d <= 9; d++) {
            int nr = (r * 10 + d) % K;
            int ncost = dist[r] + d;

            if (dist[nr] > ncost) {
                dist[nr] = ncost;
                if (!inQueue[nr]) {
                    q.push(nr);
                    inQueue[nr] = true;
                }
            }
        }
    }

    cout << dist[0] << "\n";
    return 0;
}