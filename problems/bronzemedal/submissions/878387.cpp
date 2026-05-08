#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;int main(){ios::sync_with_stdio(0);cin.tie(0);int a;cin>>a;vector<int>v(a);for(int i=0;i<a;i++)cin>>v[i];sort(v.begin(),v.end());
int b=v[a/2];auto g=lower_bound(v.begin(),v.end(),b);cout<<a-distance(v.begin(),g);}