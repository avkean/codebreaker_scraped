#include<bits/stdc++.h>
using namespace std;using ll=long long;int main(){ios::sync_with_stdio(0);cin.tie(0);int n;cin>>n;vector<ll>A(n+1),B(n+1);
for(int i=0;i<n;i++){ll a;cin>>a;A[i+1]=A[i]+a;}for(int i=0;i<n;i++){ll b;cin>>b;B[i+1]=B[i]+b;}
for(int i=0;i<2*n-1;i++){int l=max(0,i-n+1),r=min(i,n-1);
cout<<A[r+1]-A[l]+B[i-l+1]-B[i-r]<<' ';}}