#include <bits/stdc++.h>
#define int long long
using namespace std;

int a[101];

void solve() {
    int n; cin >> n;
    for (int i=1;i<=n;i++){
        cin >> a[i];
    }
    if (n%2==0){
        for (int i=1;i<=n;i++){
            if (a[i]+a[n-i+1]!=n+1){
                cout << "NO\n";
                return;
            }
        }
    }
    int cnt=0;
    for (int i=1;i<=n;i++){
        for (int j=i+1;j<=n;j++){
            if (a[i]>a[j]) cnt++;
        }
    }
    if (cnt&1) cout << "NO\n";
    else cout << "YES\n";
}

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int q; cin >> q;
    while (q--){
        solve();
    }
}