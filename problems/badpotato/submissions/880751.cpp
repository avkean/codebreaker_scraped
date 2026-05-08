#include <bits/stdc++.h>
using namespace std;

int main() {
	int n;
    cin>>n;
    int arr[n], dp[n];
    for(int i = 0; i<n; i++){
        cin>>arr[i];
    }
    dp[0] = arr[0];
    if(dp[0] == -1){
        dp[0] = 0;
    }
    for(int i = 1; i<n; i++){
        if(arr[i] == -1){
            dp[i] = 0;
        }
        else{
            dp[i] = dp[i-1]+arr[i];
        }
        //cout<<i<<" "<<dp[i]<<"\n";
    }
    sort(dp,dp+n);
    cout<<dp[n-1];
}