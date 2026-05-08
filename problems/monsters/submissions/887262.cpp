#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n;
    cin >> n;
    
    vector<pair<int,int>> monsters(n);
    for (auto& [a, b] : monsters) cin >> a >> b;
    
    sort(monsters.begin(), monsters.end()); // sort by a[i]
    
    // min-heap on b[i]
    priority_queue<int, vector<int>, greater<int>> pq;
    
    int level = 0, idx = 0;
    while (true) {
        // Add all monsters now reachable (a[i] <= level)
        while (idx < n && monsters[idx].first <= level) {
            pq.push(monsters[idx].second);
            idx++;
        }
        if (pq.empty()) break;
        
        int best_b = pq.top(); pq.pop();
        if (best_b >= level) {
            level++; // defeat it
        }
        // if best_b < level, it's expired — discard and loop again
        // but we need to retry at same level
        else {
            // expired monster discarded, try again at same level
            // loop continues naturally
        }
    }
    
    cout << level << "\n";
    return 0;
}