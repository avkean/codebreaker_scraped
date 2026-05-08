#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    cin >> N;
    int sz = 1 << N;
    
    vector<long long> H(sz);
    for (int i = 0; i < sz; i++) cin >> H[i];
    
    // Compute f(H)[mask] = max over sub ⊆ mask of H[sub]
    // using SOS-style DP
    vector<long long> fH(H);
    for (int bit = 0; bit < N; bit++) {
        for (int mask = 0; mask < sz; mask++) {
            if (mask >> bit & 1) {
                fH[mask] = max(fH[mask], fH[mask ^ (1 << bit)]);
            }
        }
    }
    
    // Valid iff f(H) == H; if so, A = H is the answer
    for (int i = 0; i < sz; i++) {
        if (fH[i] != H[i]) {
            cout << "NO\n";
            return 0;
        }
    }
    
    cout << "YES\n";
    for (int i = 0; i < sz; i++) {
        cout << H[i];
        if (i < sz-1) cout << ' ';
    }
    cout << "\n";
    return 0;
}