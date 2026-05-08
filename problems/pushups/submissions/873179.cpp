#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000001;
long long sigma[MAXN];   // sum of divisors
long long prefMax[MAXN]; // prefix maximum of sigma

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    // Sieve to compute sum of divisors
    for (int d = 1; d < MAXN; d++)
        for (int k = d; k < MAXN; k += d)
            sigma[k] += d;
    
    // Prefix maximum (answer for each N)
    prefMax[1] = sigma[1];
    for (int i = 2; i < MAXN; i++)
        prefMax[i] = max(prefMax[i-1], sigma[i]);
    
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        cout << prefMax[n] << "\n";
    }
    
    return 0;
}