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
    int x = 0;
    int x2 = 0;
    int ans = 0;
    vector <pair <int, int>> v (m);
    vector <int> v2 (m);
    vector <int> v3;
    vector <int> v4;
    for (int i = 0; i < m; i++){
		cin >> v[i].fi >> v[i].se;
        if (v[i].fi > n && v[i].se > n){
            v3.pb(1);
            x2 += 1;
        }
        if (v[i].fi < n && v[i].se < n){
            v3.pb(0);
            x += 1;
        }
	}
    v4.resize(x2 + x);
	for (int i = 0; i < x; i++){
        v4[i] = 0;
    }
    for (int i = x; i < x + x2; i++){
        v4[i] = 1;
    }
    for (int i = 0; i < v3.size(); i++){
        if (v3[i] != v4[i]){
            ans += 1;
        }
    }
    cout << ans / 2 << endl;
}
