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
    int n, m;
    cin >> n >> m;
    int count = 0;
    vector <pair <int, int>> v (n);
    vector <int> v2;
    for (int i = 0; i < n; i++){
      cin >> v[i].fi >> v[i].se;
    }
    for (int i = 0; i < n; i++){
      v2.pb(v[i].fi);
      v2.pb(v[i].se);
    }
    sort (v2.begin(), v2.end());
    for (int i = 0; i < v2.size(); i++){
      count += abs(v2[i] - v2[n - 1]);
    }
    cout << v2[n - 1] << " " << count << endl;
}