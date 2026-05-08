#include <bits/stdc++.h>
using namespace std;
int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    unsigned int n,p;
    cin >> n >> p;
    unsigned int ans=0,mult=1,cur;
    for(unsigned int i=1; i<=n; i++){
		mult*=p;
		cur=mult;
		for(unsigned int j=i; j<=n; j+=i) ans+=i*cur,cur*=mult;
	}
	cout << ans;
}
