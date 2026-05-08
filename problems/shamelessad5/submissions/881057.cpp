// Source: https://usaco.guide/general/io
//https://ide.usaco.guide/Or1SXGJiaTyuicA71Sj
#include <bits/stdc++.h>
using namespace std;

int main() {
	int N;
    cin>>N;
    int arr[N], dp[N];
    int mod = 1e9+7;
    for(int i = 0; i<N; i++){
        cin>>arr[i];
    }
    dp[0] = 1;
    for(int i = 1; i<N; i++){
        dp[i] = 1;
    }
    for(int i = 1; i<N; i++){
        for(int j = 0; j<i; j++){
            if(arr[i]%2 != arr[j]%2 && 0<arr[i]-arr[j]){
                dp[i]+= dp[j];
                dp[i] %=mod;
            }
        }   
    }
    int ans = 0;
    for(int i = 0; i<N; i++){
        ans+=dp[i];
        ans %= mod;
    }
    cout<<ans;
}
