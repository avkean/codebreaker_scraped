#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    
    int n, m;
    cin >> n >> m;
    
    vector<long long> T(n), A(n);
    for (auto& x : T) cin >> x;
    for (auto& x : A) cin >> x;
    
    while (m--) {
        long long q;
        cin >> q;
        // upper_bound gives first element > q, step back one
        int i = upper_bound(T.begin(), T.end(), q) - T.begin() - 1;
        cout << A[i] << '\n';
    }
}