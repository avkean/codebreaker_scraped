#include <iostream>
#include <algorithm>
#define int long long
using namespace std;
signed main()
{
    int n, k;
    cin >> n >> k;
    int a[n + 10], d[n + 10], pos = 0, neg = 0;
    for (int i = 0; i < n; i++)
        cin >> a[i];
    d[0] = pos = a[0];
    for (int i = 1; i < n; i++)
    {
        d[i] = ((a[i] - a[i - 1]) % k + k) % k;
        pos += d[i];
    }
    sort(d, d + n, greater<int>());
    int z = max(pos, neg);
    for (int i = 0; i < n; i++)
    {
        pos -= d[i];
        neg += k - d[i];
        z = min(z, max(pos, neg));
    }
    cout << z;
}