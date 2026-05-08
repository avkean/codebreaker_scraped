#include<bits/stdc++.h>
using namespace std;

int main(){
    long long n,k;
	cin>>n>>k;
	int arr[n];
	for (int i= 0; i<n; i++){
		cin>>arr[i];
	}
	int ans = INT_MAX;
	int l=0, r=1;
	while (r<n){
		if (arr[r] - arr[l] >= k){
			ans = min(ans, r-l);
			l += 1;
		} else {
			r += 1;
		}
	}
	cout<<ans;
	return 0;
}
	