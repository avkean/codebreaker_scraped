#include <bits/stdc++.h>
using namespace std;

int main() {
	int N;
    cin>>N;
    int arr[N];
    long long dp[N];
    for(int i = 0; i<N; i++){
        cin>>arr[i];
    }
    dp[0] = arr[0];
    if(3<=N){
        dp[1] = arr[1];
        dp[2] = arr[2];
    }
    else{
        cout<<0;
    }

        dp[2] = arr[2];
    for(int i = 3; i<N; i++){
        dp[i] = min({dp[i-3]+arr[i],dp[i-2]+arr[i],dp[i-1]+arr[i]});
    }
    if(3<=N){
        cout<<min({dp[N-3],dp[N-2],dp[N-1]});
    }
}
