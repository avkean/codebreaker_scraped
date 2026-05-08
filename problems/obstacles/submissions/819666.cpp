#include <bits/stdc++.h>
using namespace std;

#define int long long
#define pb push_back
#define all(x) (x).begin(),(x).end()

int arr[2001];
int dp[2001];

int32_t main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	int n,k;
	cin>>n>>k;
	for(int i=1;i<=n;i++)cin>>arr[i];
	int low=-1,high=2000000000;
	while(high-low>1){
		int mid=(high+low)/2;
		int cur=0;
		for(int i=1;i<=n;i++){
			dp[i]=1;
			for(int j=1;j<i;j++){
				if(abs(arr[i]-arr[j])<=(i-j)*mid){
					dp[i]=max(dp[i],dp[j]+1);
				}
			}
			cur=max(cur,dp[i]);
		}
		memset(dp,0,sizeof dp);
		if(cur>=n-k)high=mid;
		else low=mid;
	}
	cout<<high;
}
