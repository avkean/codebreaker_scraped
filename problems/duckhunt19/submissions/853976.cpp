#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, x;
    cin >> n >> x;

    long long maxl = 0;
    long long maxr = 0;
    long long h[10000005];
    for (int i = 1; i <= n; i++) {
        cin >> h[i];
    }
    for (int i = 1; i <= n; i++) {
        if (i <= x){
            maxl = max(maxl, h[i]);
        }
        else{
            maxr = max(maxr, h[i]);
        }
    }
    cout << maxl + maxr << "\n";
}