#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin >> n;
    
    vector<int> a(n + 1), pmax(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    
    pmax[1] = a[1];
    for (int i = 2; i <= n; i++) {
        pmax[i] = max(pmax[i - 1], a[i]);
    }
    
    deque<pair<int, int>> dq;
    dq.emplace_back(a[1], 1);
    
    for (int i = 2; i <= n; i++) {
        while (!dq.empty() && dq.back().first >= a[i]) {
            dq.pop_back();
        }
        dq.emplace_back(a[i], i);
        
        auto it = upper_bound(pmax.begin() + 1, pmax.end(), a[i]);
        int idx = it - pmax.begin();
        if (idx >= i) continue;
        
        int low = 0, high = dq.size() - 1, mid;
        int mi = 1e18;
        
        while (low <= high) {
            mid = (low + high) / 2;
            if (dq[mid].second <= idx) {
                low = mid + 1;
            } else {
                mi = min(mi, dq[mid].first);
                high = mid - 1;
            }
        }
        
        if (mi < a[i]) {
            cout << "seven years of misfortune\n";
            return 0;
        }
    }
    
    cout << "safe and sound\n";
    return 0;
}