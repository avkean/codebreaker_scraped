
#include <bits/stdc++.h>
using namespace std;

int main() {
	int N, M;
    cin>>N>>M;
    int arr[N+1];
    for(int i = 1; i<=N; i++){
        cin>>arr[i];
    }
    int diff1[N+1];
    for(int i = 1; i<=N; i++){
        diff1[i] = arr[i]-arr[i-1];
        if(diff1[i]>0){
            diff1[i] = 0;
        }
    }
    int diff2[N+1];
    for(int i = N; i>=1; i--){
        diff2[i] = arr[i-1]-arr[i];
        if(diff2[i]>0){
            diff2[i] = 0;
        }
    }
    long long pre1[N+1];
    pre1[0] = 0;
    for(int i = 1; i<=N; i++){
        pre1[i] = pre1[i-1] + diff1[i];
    }
    long long pre2[N+1];
    pre2[N] = 0;
    for(int i = N-1; i>=1; i--){
        pre2[i] = pre2[i+1]+diff2[i+1];
    }
    for(int i = 1; i<=M; i++){
        int a,b;
        cin>>a>>b;
        if(a<=b){
            cout<<abs(pre1[b]-pre1[a])<<"\n";
        }
        else{
            cout<<abs(pre2[a]-pre2[b])<<"\n";
        }
    }
}