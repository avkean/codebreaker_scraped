#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    
    int n, k;
    cin >> n >> k;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    
    long long S = 0;
    for (auto x : a) S += x;
    
    // Compute suffix sums starting at index 1..n-1 (0-indexed)
    // suffix[j] = a[j] + a[j+1] + ... + a[n-1]
    vector<long long> suf(n);
    suf[n-1] = a[n-1];
    for (int i = n-2; i >= 0; i--) suf[i] = suf[i+1] + a[i];
    
    // Collect suffix sums for cut positions after index 0..n-2 (0-indexed)
    // = suf[1], suf[2], ..., suf[n-1]
    vector<long long> candidates;
    for (int i = 1; i < n; i++) candidates.push_back(suf[i]);
    
    // Pick top K-1
    sort(candidates.rbegin(), candidates.rend());
    
    long long ans = S;
    for (int i = 0; i < k-1; i++) ans += candidates[i];
    
    cout << ans << "\n";
    return 0;
}