#include <bits/stdc++.h>
using namespace std;

int main() {
	int N;
    cin>>N;
    long long arr[N], l[N], r[N];
    for(int i = 0;i<N; i++){
        cin>>arr[i];
    }
    vector<int> k;
    k.push_back(0);
    l[0] = -1;
    for(int i = 1; i<N; i++){
        while(k.size() !=0 and arr[k.back()]>arr[i]){
            k.pop_back();
        }
        if(k.size() !=0){
            l[i] = k.back();
        }
        else{
            l[i] = -1;
        }
        k.push_back(i);
    }
    k.clear();
    k.push_back(N-1);
    r[N-1] = N;
    for(int i = N-2; 0<=i; i--){
        while(k.size() !=0 and arr[k.back()]>arr[i]){
            k.pop_back();
        }
        if(k.size() !=0){
            r[i] = k.back();
        }
        else{
            r[i] = N;
        }
        k.push_back(i);
    }
    long long result = 0;
    for(int i = 0; i<N; i++){
        result += arr[i]*(i-l[i])*(r[i]-i);
    } 
    cout<<result;
}
