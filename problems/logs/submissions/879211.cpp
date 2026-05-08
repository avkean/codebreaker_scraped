#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    ll N, K;
    cin >> N >> K;
    
    vector<ll> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    
    // Check if max length m is achievable with <= K cuts
    auto check = [&](ll m) -> bool {
        ll cuts = 0;
        for (int i = 0; i < N; i++) {
            // Need ceil(A[i]/m) pieces => ceil(A[i]/m) - 1 cuts
            cuts += (A[i] + m - 1) / m - 1;
            if (cuts > K) return false; // early exit
        }
        return cuts <= K;
    };
    
    ll lo = 1, hi = *max_element(A.begin(), A.end());
    
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        if (check(mid)) {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }
    
    cout << lo << "\n";
    return 0;
}