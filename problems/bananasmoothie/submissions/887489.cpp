
#include<bits/stdc++.h>
#define int long long 
using namespace std;

signed main(){ 
	int n, k,ans=0;
	cin>>n>>k;
	vector<int> store(n);
	for (int i = 0; i<n; i++) {
		cin>>store[i];
	}
	sort(store.rbegin(),store.rend());

    for (int i = k-1; i<n; i += k) {
		if (store[i] >= 0) ans += store[i];
		else break;
	}
	cout<<ans;
	return 0;
}