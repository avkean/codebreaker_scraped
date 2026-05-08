#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n, m;
    cin >> n >> m;
    
    vector<long long> X(n + 1, 1000000000LL); // default for unconstrained
    vector<long long> maxC(n + 1, 0);
    
    vector<tuple<int,int,long long>> constraints(m);
    
    for (int i = 0; i < m; i++) {
        int a, b;
        long long c;
        cin >> a >> b >> c;
        constraints[i] = {a, b, c};
        maxC[a] = max(maxC[a], c);
        maxC[b] = max(maxC[b], c);
    }
    
    // Set X[i] = maxC[i] for constrained indices
    for (int i = 1; i <= n; i++) {
        if (maxC[i] > 0) {
            X[i] = maxC[i];
        }
    }
    
    for (int i = 1; i <= n; i++) {
        cout << X[i];
        if (i < n) cout << " ";
    }
    cout << "\n";
    
    return 0;
}