/*
    author:     ZH-170
    created_at: 2026-04-26 01:02:17
*/

#include <bits/stdc++.h>
#define pb push_back
#define lint long long int
using namespace std;
    
int main() {

    ios::sync_with_stdio(false); cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n+1), b(n+1);
    for (int i = 0; i < n; i ++) {
        cin >> a[i+1];
    }
    for (int i = 0; i < n; i ++) {
        cin >> b[i+1];
    }

    vector<int> dp_a(n+1, 0), dp_b(n+1, 0);
    dp_a[1] = 0;
    dp_b[1] = 0;

    for (int i = 2; i <= n; i ++) {
        dp_a[i] = min( max(dp_a[i-1], abs(a[i]-a[i-1])), max(dp_b[i-1], abs(a[i]-b[i-1])) );
        dp_b[i] = min( max(dp_a[i-1], abs(b[i]-a[i-1])), max(dp_b[i-1], abs(b[i]-b[i-1])) );
    }

    cout << min(dp_a[n], dp_b[n]) << endl;
    
    return 0;
}
