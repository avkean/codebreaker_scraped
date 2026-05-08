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
    int n, m, k;
    cin >> n >> m >> k;
    int ans = 0;
    int l = -1;
    int r = -1;
    vector <int> v (n);
    vector <int> cnt (m + 2, 0);
    for (int i = 0; i < n; i++){
        cin >> v[i];
    }
    for (int i = 0; i < n; i++){
        if (l == -1){
            if (v[i] == k){
                ans += 1;
                l = k - 1;
                r = k + 1;
            }
            else {
                cnt[v[i]] += 1;
                cout << 0 << " ";
                continue;
            }
        }
        else {
            if (v[i] > l && v[i] < r){
                ans += 1;
            }
            else {
                cnt[v[i]] += 1;
            }
        }
        while (l >= 1 && cnt[l] > 0) {
            ans += cnt[l];
            cnt[l] = 0;
            l--;
        }
        while (r <= m && cnt[r] > 0) {
            ans += cnt[r];
            cnt[r] = 0;
            r++;
        }
        cout << ans << " ";
    }
}
