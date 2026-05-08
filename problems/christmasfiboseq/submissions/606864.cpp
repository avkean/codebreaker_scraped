#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF 1000000000000000000
#define MOD 998244353

int a[10000001], d[10000001];

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int n, ans = 1;
    cin >> n;
    for(int i = 2; i <= n; i++) {
        a[i] = i*i-i-1;
        d[i] = 1;
    }
    for(int i = 2; i <= n; i++) {
        if(a[i] == 1) {
            ans += d[i];
            continue;
        }
        int p = a[i];
        for(int j = i; j <= n; j += p) {
            int cnt = 0;
            while(a[j] % p == 0) {
                a[j] /= p;
                cnt++;
            }
            d[j] *= cnt+1;
        }
        ans += d[i];
    }
    cout << ans << '\n';
}
