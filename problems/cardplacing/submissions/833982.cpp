#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main() {
	int n,a,b,x;
    cin>>n>>a>>b;
    vector<int>v;
    vector<int>v1;
    for(int i=0;i<n;i++){
        v.push_back(0);
    }
    for(int i=0;i<a;i++){
        cin>>x;
        v[x-1]=1;
    }
    for(int i=0;i<b;i++){
        cin>>x;
        v[x-1]=2;
    }
    if(abs(v[0]-v[1])==1){
        v1.push_back(v[0]);
    }
    for(int i=1;i<n-1;i++){
        if(abs(v[i]-v[i-1])==0&&abs(v[i]-v[i+1])==0) continue;
        v1.push_back(v[i]);
    }
    if(abs(v[n-1]-v[n-2])==1){
        v1.push_back(v[n-1]);
    }
    if(v[0]==1&&v.back()==1) cout<<"Bob";
    else cout<<"Alice";
}