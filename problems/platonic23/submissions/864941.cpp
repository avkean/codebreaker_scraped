#include <bits/stdc++.h>
using namespace std;

int main() {
	int n,m;
    cin>>n>>m;
    int arr[n];
    int arr1[n];
    int ans;
    for(int i = 0; i<n; i++){
        cin>>arr[i];
        arr1[i] = arr[i];
    }
    int k;
    int maxim = 0;
    int arr2[n];
    sort(arr1,arr1+n);
    int l = 0;
    int r = arr1[n-1];
    while(l<=r){
        int mid = (l+r)/2;
        //cout<<mid<<"\n";
        k = 0;
        maxim = 0;
        for(int i = 0;i<n; i++){
            if(mid>=arr[i]){
                arr2[i] = 0;
            }
            else{
                arr2[i] = 1;
            }
            //cout<<arr2[i]<<" ";
        }
        //cout<<"\n";
        for(int i = 0; i<n; i++){
            if(arr2[i]==1){
                k ++;
                //cout<<k<<" ";
            }
            if(arr2[i]==0 or i == n-1){
                if(maxim<k){
                    maxim = k;
                    //cout<<maxim<<"\n";
                }
                k = 0;
                
            }
        }
        if(maxim>=m){
            ans = mid;
            l = mid+1;
        }
        else{
            r = mid-1;
        }
        }
        cout<<ans;
    }
