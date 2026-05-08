// Online C++ compiler to run C++ program online
#include <iostream>
#include<vector>
#include<algorithm>
using namespace std;
int main() {ios::sync_with_stdio(0);cin.tie(0);int n,k,a;cin>>n>>k;vector<pair<int,int>>v(n);for(int i=1;i<=n;i++){cin>>a;v.push_back({a,i});}sort(v.begin(),v.end(),greater<pair<int,int>>());int g=v[0].first;vector<int>x={v[0].second};for(int i=1;i<n;i++){if(v[i].first<=g-k){g=v[i].first;x.push_back(v[i].second);}}cout<<x.size()<<'\n';for(int f:x)cout<<f<<' ';}