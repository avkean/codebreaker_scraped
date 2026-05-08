#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define endl '\n'
#define endll cout << '\n'
#define sp ' '
#define pii pair<int,int>

int32_t main() {ios_base::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
    int n,q;
    cin >> n >> q;
    vector<int> a(n+1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    vector<ll> pref(n+1);
    for (int i = 1; i <= n; i++) pref[i] = pref[i-1] + a[i];
    while (q--) {
        int l,r;
        cin >> l >> r;
        cout << pref[r] - pref[l-1] << endl;
    }
}