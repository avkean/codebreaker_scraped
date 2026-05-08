#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define all(v) (v).begin(), (v).end()
#define sz(x) (int)(x).size()

void solve() {
    int n;
    if (!(cin >> n)) return;
    
    vector<int> day_shifts(n);
    for (int i = 0; i < n; i++) {
        cin >> day_shifts[i];
    }
    
    vector<int> night_shifts(n);
    for (int i = 0; i < n; i++) {
        cin >> night_shifts[i];
    }
    
    int overtime_limit;
    cin >> overtime_limit;
    
    sort(all(day_shifts));
    sort(night_shifts.rbegin(), night_shifts.rend());
    
    ll total_overtime_pay = 0;
    for (int i = 0; i < n; i++) {
        int total_minutes = day_shifts[i] + night_shifts[i];
        if (total_minutes > overtime_limit) {
            total_overtime_pay += (total_minutes - overtime_limit) * 100LL;
        }
    }
    
    cout << total_overtime_pay << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t = 1;
    // cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}