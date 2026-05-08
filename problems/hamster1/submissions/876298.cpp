#include <bits/stdc++.h>
using namespace std;

int main() {
	int N,K;
    cin>>N>>K;
    int arr[N], dp[N];
    for(int i = 0; i<N; i++){
        cin>>arr[i];
    }
//dp[x] stores the shortest energy to get to step x (index 1)
    if(N<=K){
        dp[0] = 0;
        for(int i = 1; i<N; i++){
            dp[i] = abs(arr[i]-arr[0]);
            for(int j = 1; j<i; j++){
                dp[i] = min(dp[i], dp[j]+abs(arr[i]-arr[j]));
        }
        //cout<<i<<" "<<dp[i]<<"\n";
        }
    }
    else if(K<N){
        dp[0] = 0;
        for(int i = 1; i<K; i++){
            dp[i] = abs(arr[i]-arr[0]);
            for(int j = 1; j<i; j++){
                dp[i] = min(dp[i], dp[j]+abs(arr[i]-arr[j]));
        }
        //cout<<i<<" "<<dp[i]<<"\n";
    }
        for(int i = K; i<N; i++){
            dp[i] = dp[i-K] + abs(arr[i-K]-arr[i]);
            for(int j = i-K+1; j<i; j++){
                dp[i] = min(dp[i],dp[j]+abs(arr[i]-arr[j]));   
        }
        //cout<<i<<" "<<dp[i]<<"\n"; 
        }      
    }
    cout<<dp[N-1];
}


