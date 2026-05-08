#include <bits/stdc++.h>
using namespace std;

int main() {
	int N;
    cin>>N;
    long long R = 1000000000+100000000000000;
    long long L = 1;
    long long arrA[N];
    long long arrB[N];
    long long arr[N];
    int x = 0;
    long long ans;
    for(int i = 0; i<N; i++){
        cin>>arrA[i];
        cin>>arrB[i];
    }
    while(L<=R){
        x = 0;
        long long mid = (R+L)/2;
        for(int i = 0; i<N; i++){
            arr[i] = (mid-arrA[i])/arrB[i];
        }
        sort(arr,arr+N);
        for(int i = 0; i<N; i++){
            if(arr[i]<i){
                x = 1;
            }
        }
        if(x == 1){
            L = mid+1;
        }
        else{
            R = mid-1;
            ans = mid;
        }
    }
    cout<<ans;
}
