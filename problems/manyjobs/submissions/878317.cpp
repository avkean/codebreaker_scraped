#include <bits/stdc++.h>
using namespace std;
#define int long long 

int32_t main() 
{
    ios_base::sync_with_stdio(0);cin.tie(0);
    
    
    int n; cin>>n;
    
    vector<pair<int,int>> v(n);
    for(auto& [a,b] : v){
      cin>>a>>b;
      
    }
    sort(v.begin(),v.end(),[&](auto a,auto b){return a.second < b.second;});
    int cur = 0;
    for(auto& [a,b] : v){
      if(cur > b-a){
        cout<<"No";
        return 0;
      }
      cur += a;
    }
    cout<<"Yes";
    
    return 0;
}