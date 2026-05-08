#include<bits/stdc++.h>
#define int long long
using namespace std;

signed main(){
    int ans=0, n;
	cin>>n;
	vector<int> a(n),b(n);
	for (int i = 0; i<n; i++){
		cin>>a[i];
	}

	for (int i = 0; i<n; i++){
		cin>>b[i];
	}
    for (int i = 0; i<n; i++){
		ans += min(a[i],b[i]);
	}
cout<<ans;
	return 0;
}