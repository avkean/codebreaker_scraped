#include <iostream>
#define int long long 
using namespace std;
int m = 1e9+7;
main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int n;
    cin>>n;
    int arr[n];
    int dp[n];
    for (int i=0;i<n;i++){
        cin>>arr[i];
    }
    dp[0] = 1;
    int mx = arr[0], idx=0;
    for (int i=1;i<n;i++){
        if (arr[i]>mx){
            mx = arr[i];
            dp[i] = (dp[idx]*((i-idx+1)%m))%m;
            idx = i;
        }
        else dp[i] = dp[i-1];
    }
    cout << dp[n-1];
}