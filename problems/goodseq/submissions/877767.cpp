#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n;
    cin >> n;
    
    map<long long, long long> cnt;
    for (int i = 0; i < n; i++) {
        long long a; cin >> a;
        cnt[a]++;
    }
    
    long long removed = 0;
    for (auto& [v, c] : cnt) {
        if (c >= v) {
            // Can keep v: remove excess
            removed += c - v;
        } else {
            // Must discard all
            removed += c;
        }
    }
    
    cout << removed << "\n";
    return 0;
}