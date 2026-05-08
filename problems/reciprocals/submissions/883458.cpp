// Source: https://usaco.guide/general/io

#include <bits/stdc++.h>
using namespace std;

int main() {


 long long n;
    cin >> n;
    long long m;
    cin >> m;
    if(n%m==0){
        for(long long i=0;i<n;i++){
        cout<<n/m<<" ";
    }
    }
    else{
    for(long long i=0;i<m-1;i++){
        cout<<"1"<<" ";
    }
    for(long long j=0;j<n-m+1;j++){
        cout<<n-m+1<<" ";
    }
    }
}