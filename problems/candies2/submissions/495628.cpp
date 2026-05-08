#include <iostream>
#define int long long 
using namespace std;
main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int n,k;
    cin>>n>>k;
    int arr[n];
    for (int i=0;i<n;i++){
        cin>>arr[i];
    }
    int sum = 0;
    for (int i=1;i<n;i++){
        if (arr[i-1]>=k){
            sum+=arr[i];
            arr[i]=0;
            sum+=arr[i-1]-k;
            arr[i-1] = k;
        }
        if (arr[i-1]+arr[i]>k){
            sum+= arr[i]+arr[i-1] -k;
            arr[i]-=arr[i]+arr[i-1] -k;
        }

    }
    cout << sum;
}