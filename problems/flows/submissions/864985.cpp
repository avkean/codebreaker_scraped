#include <bits/stdc++.h>
using namespace std;

int main() {
	int N;
    cin>>N;
    vector<int> k;
    long long arr[N];
    long long ans[N];
    for(int i = 0; i<N; i++){
        cin>>arr[i];
    }
    ans[0] = arr[0]+1;
    k.push_back(0);
    for(int i = 1; i<N; i++){
        while(k.size()!=0 and arr[k.back()]<arr[i]){
            k.pop_back();
        }
        if(k.size() != 0){
            ans[i] = ans[k.back()]+(i-k.back())*arr[i];
        }
        else{
            ans[i] = (i+1)*arr[i]+1;
        }
        k.push_back(i);
    }
    for(int i = 0; i<N; i++){
        cout<<ans[i]<<" ";
    }
}
    