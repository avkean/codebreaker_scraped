#include <bits/stdc++.h>
using namespace std;
#define int long long
#ifdef LOCAL
#include "debug.h"
#else
#define debug(...)
#endif
const int INF=4e18;

int32_t main()
{
    cin.tie(0);ios::sync_with_stdio(0);
    int n,q; cin>>n>>q;
    map<string, string> mp1,mp2;
    for(int i=0;i<n;i++)
    {
        string name,nickname;
        cin>>name>>nickname;
        mp1.insert({name, nickname});
        mp2.insert({nickname,name});
    }
    while(q--)
    {
        int type;
        cin>>type;
        if(type==1)
        {
            string name; cin>>name;
            cout<<mp1[name]<<'\n';
        }
        else
        {
            string nickname; cin>>nickname;
            cout<<mp2[nickname]<<'\n';
        }
    }
    return 0;
}