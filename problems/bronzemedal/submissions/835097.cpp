#include <bits/stdc++.h>
using namespace std;
int n;
map<int,int>mp;
signed main()
{
    cin>>n;
    vector<int>v(n);
    for(int i=0;i<n;i++)
    {
        cin>>v[i];
        mp[v[i]]++;
    }
    sort(v.begin(),v.end()); v.erase(unique(v.begin(),v.end()),v.end());
    int sz=v.size();
    int ans=0,req=n/2+ (n%2==0? 0:1 );
    for(int i=sz-1;i>=0;i--)
    {
      ans+=mp[v[i]];
      if(ans>=req)break;
    }
    cout<<ans;
}

