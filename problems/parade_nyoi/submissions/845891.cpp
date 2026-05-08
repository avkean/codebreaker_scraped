#include <bits/stdc++.h>
using namespace std;
#define int long long
#define MAX LLONG_MAX
#define MIN LLONG_MIN
#define fi first
#define se second
#define lb lower_bound
#define ub upper_bound
#define pb push_back
#define pf push_front
const int mod = 1e9 + 7;
signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n;
    cin >> n;
    int ans = 0;
    vector <int> v (n);
    vector <pair <int, int>> s;
    for (int i = 0; i < n; i++){
        cin >> v[i];
    }
    for (int i = 0; i < n; i++) {
        while (!s.empty() && s.back().fi < v[i]) {
            auto x = s.back();
            s.pop_back();
            if (i - x.se >= 2){
                ans += 1;
            }
        }
        if (!s.empty()) {
            if (i - s.back().se >= 2){
                ans += 1;
            }
        }
        s.push_back({v[i], i});
    }
    cout << ans << endl;
}
