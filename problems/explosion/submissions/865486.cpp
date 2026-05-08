#include<bits/stdc++.h>
#define int long long
using namespace std;int a,b;
signed main(){ios::sync_with_stdio(0);cin.tie(0);int q,d,e;cin>>q>>a>>b;vector<vector<int>>c;for(int i=1;i<=q;i++){cin>>d>>e;c.push_back({abs(d-a)+abs(e-b),i});}stable_sort(c.begin(),c.end());for(auto j:c)cout<<j[1]<<' ';}