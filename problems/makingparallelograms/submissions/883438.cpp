// Source: https://usaco.guide/general/io

#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n; cin >> n;
    int p = 0;
    vector <int> a(n);
    for (int i = 0; i < n; ++i){
        cin >> a[i];
    }
    sort (a.begin(),a.end());
    
    for (int i = 1; i < n; ++i){
        if (a[i] == a[i-1]){
            ++p;
            ++i;
        }
    }
    cout << p /2 << "\n";

    return 0;
}
