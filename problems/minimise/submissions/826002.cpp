#include "bits/stdc++.h"
#define debug(x) cout << #x << " is " << x << endl;
using namespace std;
template<typename T> using min_pq = priority_queue<T, vector<T>, greater<T>>;
#define int long long

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int n, k; cin >> n >> k;
    int count = 0, low = LLONG_MAX;
    for (int i = 0; i < n; ++i) {
        int e; cin >> e;
        if (e < low) {
            count = 1; 
            low = e;
        } else if (e == low) count++;
    }
    k--;
    int temp = n - count;
    if (temp % k == 0) cout << temp / k << '\n';
    else cout << temp / k + 1 << '\n';
    return 0;
}