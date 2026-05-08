#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1e9 + 7;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n;
    cin >> n;
    
    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    
    // Sum of all
    long long sum = 0;
    for (int i = 0; i < n; i++)
        sum = (sum + a[i] % MOD) % MOD;
    
    // Product of first and last
    long long product = (a[0] % MOD) * (a[n-1] % MOD) % MOD;
    
    // A[0] - sum of A[1..N-1]
    long long other = 0;
    for (int i = 1; i < n; i++)
        other = (other + a[i] % MOD) % MOD;
    long long diff = (a[0] % MOD - other + MOD) % MOD;
    
    cout << sum << " " << product << " " << diff << "\n";
    return 0;
}