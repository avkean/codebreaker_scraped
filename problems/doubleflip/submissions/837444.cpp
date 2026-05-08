#include<bits/stdc++.h>
using namespace std;
#define int long long

int32_t main(){
	cin.tie(0)->sync_with_stdio(0);
	cout.tie(0);
	int n;
	cin >> n;
	if (n==2){
		int x,y;
		cin>>x>>y;
		cout<<x-y;
		return 0;
	} else{
		int cnt = 0;
		int ans = 0;
		for (int i=0;i<n;i++){
           int x;
		cin>>x;
			if(cnt==0){
				ans+=x;
				cnt++;
			}else{
				ans-=x;
				cnt=0;
			}
		}
		cout<<abs(ans);
	}

	return 0;
}

