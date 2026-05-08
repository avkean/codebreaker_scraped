#include <bits/stdc++.h>
#define show(x,y) cout << y << " " << #x << endl;
using namespace std;
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    long long n, m, cnt = 0;; 
    cin >> n >> m; 
    long long arr[n];
    for (long long i = 0; i < n; i++) {
        arr[i] = 0;
    }
    for (long long i = 0; i < m; i++) {
        long long j, k;
        cin >> j >> k;
        arr[j - 1] += 1;
        arr[k] -= 1;
    }
    long long tmp = 0, ans = 999999999999999;
    for (long long i = 0; i < n; i++) {
        tmp += arr[i];
        ans = min(ans, tmp);
    }
    cout << ans << endl;
}