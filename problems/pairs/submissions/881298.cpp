#include <bits/stdc++.h>
using namespace std;

#define int long long

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
	int n,m; cin >> n >> m;
	int a[n]; for (int i = 0; i < n; i++) cin >> a[i];
	vector<int> pos,neg;
	int numzeros = 0;
	for (int i = 0; i < n; i++) {
		if (a[i] > 0) pos.push_back(a[i]);
		else if (a[i] < 0) neg.push_back(-a[i]);
		else numzeros++;
	}
	sort(pos.begin(), pos.end());
	sort(neg.begin(), neg.end());
	int numneg = pos.size()*neg.size();
	int zeroprod = n*(n-1)/2-(n-numzeros)*(n-numzeros-1)/2;
	if (numneg < m) {
		//ans is > 0
		if (numneg+zeroprod >= m) {cout << 0; return 0;}
		int l = 1, h = 2e18;
        int rem = m-numneg-zeroprod;
		while (h-l > 1) {
			int mid = (h+l)/2;
			int c = 0;
			for (auto i:pos) {
				c += upper_bound(pos.begin(), pos.end(), mid/i)-pos.begin();
				if (i*i <= mid) c--;
			}
			for (auto i:neg) {
                c += upper_bound(neg.begin(), neg.end(), mid/i)-neg.begin();
                if (i*i <= mid) c--;
            }
            c/=2;
            if (c >= rem) h=mid;
            else l = mid;
        }
        cout << l+1;
				
	}
	else {
		//ans is <0
        int l = 1, h = 2e18;
        while (h-l > 1) {
            int mid = (h+l)/2;
            int c = 0;
            for (auto i:pos) {
                //so you want to find the number with product > mid = m
                c += neg.end()-upper_bound(neg.begin(), neg.end(), mid/i);
            }
            if (c >= m) l = mid;
            else h = mid;
        }
        cout << -l-1;
	}
}