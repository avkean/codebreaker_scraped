#include <bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i,s,n) for(int i=s;i<=n;i++)
#define vi vector<int>
#define pb push_back
#define pii pair<int,int>
#define eb emplace_back
#define fi first
#define se second
#define tup pair<int, pii>


signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n,k;
    cin>>n>>k;
    vi h(n+5);
    rep(i,1,n) cin>>h[i];
    deque<pii> dq;
    int total=(h[n]+k-1)/k;
    int change=total*k,ans=total;
    dq.pb({n-k+1, total});
  
    for(int i=n;i>=1;i--) {
		if(!dq.empty()) {
		pii u=dq.front();
		if(dq.front().fi>i) {
			dq.pop_front();
			total-=u.se;
		}
		h[i]-=change;
		change-=total;
		}
		if(h[i]<=0) continue;
		if(i>=k) {
			int c = (h[i]+k-1)/k;
			dq.pb({i-k+1,c});
			ans+=c;
			total+=c;
			change+=(k-1)*c;
			h[i]-=k*c;
		}
	}
	int mx=0;
	rep(i,1,k-1) mx=max(mx,(h[i]+i-1)/i);
	cout << ans+mx;
    return 0;
}
