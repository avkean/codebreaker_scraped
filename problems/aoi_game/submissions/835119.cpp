#include <bits/stdc++.h>
#define Nmax 300009
using namespace std;
int n,t;
signed main()
{
    cin>>t;
    while(t--)
    {
        cin>>n;
        map<int,int>mp;
        int a[Nmax];
        memset(a,0,sizeof(a));
        bool check=0,cc=0;
        for(int i=1;i<=n;i++)
        {
            cin>>a[i];
            mp[a[i]]++;
        }
        for(int i=1;i<=n;i++)
        {
            int x=a[i];
            if(mp[x]>2 || (mp[x]==2 && check==1))
            {
                cout<<"No\n";
                cc=1;
                break;
            }
            else if(mp[x]==2)
            {
                if (mp[x+1]==0)
                {
                    mp[x]--;
                    check=1;
                }
                else
                {
                    cout<<"No\n";
                    cc=1;
                    break;
                }
            }
        }
        if(cc==0)cout<<"Yes\n";

    }
}

