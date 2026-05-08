#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int N;
    ll K;
    cin >> N >> K;
    
    vector<ll> X(N), C(N);
    for (int i = 0; i < N; i++) cin >> X[i];
    ll A;
    cin >> A;
    for (int i = 0; i < N; i++) cin >> C[i];
    
    // Min-heap of costs available so far
    priority_queue<ll, vector<ll>, greater<ll>> pq;
    
    ll capacity = K;
    ll totalCost = 0;
    bool possible = true;
    
    for (int i = 0; i < N; i++) {
        pq.push(C[i]); // drink available at gym i
        
        // Buy cheapest drinks until capacity >= X[i]
        while (capacity < X[i]) {
            if (pq.empty()) { possible = false; break; }
            totalCost += pq.top();
            pq.pop();
            capacity += A;
        }
        
        if (!possible) break;
    }
    
    cout << (possible ? totalCost : -1LL) << "\n";
    return 0;
}