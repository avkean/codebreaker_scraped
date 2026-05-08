#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    long long N, D, K;
    cin >> N >> D >> K;
    
    vector<long long> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    
    sort(A.begin(), A.end());
    
    // prefix[i] = sum of A[0..i-1]
    // prefixHalf[i] = sum of A[0..i-1] / 2 (floor)
    vector<long long> prefix(N + 1, 0), prefixHalf(N + 1, 0);
    for (int i = 0; i < N; i++) {
        prefix[i + 1] = prefix[i] + A[i];
        prefixHalf[i + 1] = prefixHalf[i] + A[i] / 2;
    }
    
    // Can we defeat 'mid' enemies?
    // Take A[0..mid-1], apply spells to last min(K,mid) of them
    auto canDefeat = [&](long long mid) -> bool {
        if (mid == 0) return true;
        long long spells = min(K, mid);
        long long noSpell = mid - spells;
        
        // Cost = prefix sum of no-spell enemies + halved sum of spell enemies
        long long cost = prefix[noSpell]
                       + (prefixHalf[mid] - prefixHalf[noSpell]);
        
        return cost <= D;
    };
    
    long long lo = 0, hi = N, ans = 0;
    while (lo <= hi) {
        long long mid = (lo + hi) / 2;
        if (canDefeat(mid)) {
            ans = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    
    cout << ans << endl;
    return 0;
}