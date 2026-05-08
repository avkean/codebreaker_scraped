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
    for(int &x : a) cin >> x;
    sort(a.begin(), a.end());
    int ans = 2e9;
    for(int k=a[0];k<=a[n-1]; k++) {
        int cur = 0;
        for(int x : a){
            cur += abs(x-k)*abs(x-k);
        }
        ans = min(ans, cur);
    }
    cout << ans;
}