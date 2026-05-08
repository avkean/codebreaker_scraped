#include <bits/stdc++.h>
using namespace std;
#define int long long
#ifdef LOCAL
#include "debug.h"
#else
#define debug(...)
#endif
const int INF = 4e18;
const int MAXN = 1e5+5;

int32_t main()
{
    cin.tie(0);ios::sync_with_stdio(0);
    int n; cin>>n;
    map<string, int> mp1;
    vector<int> freq(MAXN);
    for(int i=0;i<n;i++)
    {
        int t;cin>>t;
        if(t==1)
        {
            string s;
            int i;
            cin>>s>>i;
            if(mp1.count(s)) {freq[mp1[s]]--;}
            freq[i]++; 
            mp1[s] = i;
        }
        else if(t==2)
        {
            int x; cin>>x;
            cout<<freq[x]<<'\n';
        }
    }
    return 0;
}