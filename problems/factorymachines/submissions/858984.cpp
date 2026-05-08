
#include <bits/stdc++.h>
#include <cmath>
using namespace std;

int main() {
    ios::sync_with_stdio(false),cin.tie(0);
	long long N,K;
    cin>>N>>K;
    int arr[N];
    for(int i = 0; i<N; i++){
        cin>>arr[i];
    }
    long long r,l;
    r = K*arr[N-1];
    l = 1;
    long long mid;
    long long ans;
    long long k = 0;
    while(l<=r){
        k = 0;
        mid = (l+r)/2;
        for(int i = 0; i<N; i++){
            k += mid/arr[i];
        }
        if(K<=k){
            r = mid-1;
            ans = mid;
        }
        else{
            l = mid+1;
        }

    }
    cout<<ans;
}