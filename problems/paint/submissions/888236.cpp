#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define endl '\n'
#define endll cout << '\n'
#define sp ' '
#define pii pair<int,int>

int32_t main() {ios_base::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    ll ans = 0;
    for(int i=0;i<n;i++){
        int x;
        cin >> x;
        ans += x;
    }
    for(int i=0;i<n;i++){
        cin >> a[i];
    }   
    sort(a.begin(), a.end(),greater<>());
    for(int i=0;i<n;i++){
        ans += a[i] * i;
    }
    cout << ans;
}