// Source: https://usaco.guide/general/io

#include <bits/stdc++.h>
using namespace std;

int main() {
	int N;
    cin>>N;
    vector<int> k;
    long long arr[N];
    long long l[N], r[N], ans[N];
    for(int i = 0; i<N; i++){
        cin>>arr[i];
    }
    for(int i = 0; i<N; i++){
        while(k.size() != 0 and arr[k.back()]>arr[i]){
            k.pop_back();
        }
        if(k.size() != 0){
            l[i] = l[k.back()] + arr[i]*(i-k.back());
        }
        else{
            l[i] = arr[i]*(i+1);
        }
        k.push_back(i);
    }
    k.clear();
    for(int i = N-1; 0<=i; i--){
        while(k.size() != 0 and arr[k.back()]>arr[i]){
            k.pop_back();
        }
        if(k.size() != 0){
            r[i] = r[k.back()] + arr[i]*(k.back()-i);
        }
        else{
            r[i] = arr[i]*(N-i);
        }
        k.push_back(i);
    }
    for(int i = 0; i<N; i++){
        ans[i] = r[i] + l[i]-arr[i];
    }
    sort(ans,ans+N);
    cout<<ans[N-1];
}
