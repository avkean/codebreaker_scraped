#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    long long n, m;
    cin >> n >> m;
    
    vector<pair<long long,long long>> intervals(n);
    
    for (int i = 0; i < n; i++) {
        long long d, r;
        cin >> d >> r;
        long long L = max(0LL, d - r);
        long long R = min(m, d + r);
        intervals[i] = {R, L};  // sort by right end
    }
    
    // Sort by right endpoint
    sort(intervals.begin(), intervals.end());
    
    int speakers = 0;
    long long last = -1;  // position of last placed speaker
    
    for (int i = 0; i < n; i++) {
        long long R = intervals[i].first;
        long long L = intervals[i].second;
        
        if (last < L) {
            // Not covered — place speaker at right end
            last = R;
            speakers++;
        }
        // else already covered by last speaker
    }
    
    cout << speakers << "\n";
    return 0;
}