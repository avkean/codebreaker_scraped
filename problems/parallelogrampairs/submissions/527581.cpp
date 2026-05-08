#include <bits/stdc++.h>
using namespace std;
#define int long long
int n, m, a[500005], b[500005];
int bsta (int l, int r) {
    if (l==r) return l;
    int mid=(l+r)/2, j=0;
    for (int i=0; i<n; i++) {
        while (abs(a[i]-b[j])>mid && j<m) j++;
        if (j==m) return bsta(mid+1, r);
        j++;
    }
    return bsta(l, mid);
}
int32_t main() {
	cin >> n >> m;
	for (int i=0; i<n; i++) cin >> a[i];
	for (int i=0; i<m; i++) cin >> b[i];
	sort (a, a+n); sort (b, b+m);
	cout << bsta(0, max(a[n-1]-b[0], b[m-1]-a[0])) << "\n";
	return 0;
}