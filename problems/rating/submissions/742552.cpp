#include <bits/stdc++.h>
using namespace std;
#define int long long
#define rep0(i, n) for(int i = 0; i<n;i++)
#define rep(i,s,n) for(int i=s;i<=n;i++)
#define vi vector<int>
#define pb push_back
#define pii pair<int,int>
#define fi first
#define se second
#define pq priority_queue<int>

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n;
    cin >> n;
    int a[n+5]{}, pre[n+5]{}, suf[n+5]{},
		pre2[n+5]{}, suf2[n+5]{};
    rep(i,1,n) {
		cin >> a[i];
		pre[i] = a[i]+pre[i-1];
		pre2[i] = pre2[i-1]+a[i]*a[i];
	}
	for(int i=n;i>0;i--) {
		suf[i]=suf[i+1]+a[i];
		suf2[i] = suf2[i+1]+a[i]*a[i];
	}
	
	rep(i,1,n) {
		cout << (n-2*i+1)*a[i]*a[i] + suf2[i+1]
				- pre2[i-1]-2*a[i]*(suf[i+1] - pre[i-1]) << ' ';
	}
    return 0;
}

