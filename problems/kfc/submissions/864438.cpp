#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    long double t,n,x,k; cin >> t >> n >> x >> k;
    t -= x/k;
    long double d,s,w;
    for (int i=0; i<n; i++){
        cin >> d >> s >> w;
        t -= d/s;
        t -= w;
    }
    cout << static_cast<long long>(round(t));
}