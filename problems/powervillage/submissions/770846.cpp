#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);

    int n, k; cin >> n >> k;

    vector <int> v;
    for (int i = 0; i < n; i++){
        int p; cin >> p;
        v.push_back(p);
    }

    deque <int> diff;
    for (int i = 0; i < n; i++){
        if (i != 0){
            diff.push_back(abs(v[i] - v[i - 1]));
        }
    }
    
    sort(diff.begin(), diff.end());

    int ans = 0;
    for (int i = 0; i < (n - k); i++){
        ans += diff[i];
    }

    cout << ans;
}