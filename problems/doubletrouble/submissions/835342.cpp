#include <bits/stdc++.h>
#define Nmax 300009
#define mod 1000000007
#define int long long
#define ed "\n"
using namespace std;
int n,t,k;
map<int,int>mp;
multiset<int>s;
int process(int base, int power)
{
    for(int i=1;i<=power;i++)
    {
        base=(base*2)%mod;
    }
    return base;
}
signed main()
{
    cin>>n>>k;
    int ma=0;
    for(int i=1;i<=n;i++)
    {
        int x; cin>>x; s.insert(x);
        ma=max(ma,x);
        mp[x]++;
    }
    if(mp[ma]==n)
    {
        if(k<=n)cout<<ma*2;
        else//k>n
        {
            int rem=k/n; n=k%n;
            while(rem--)
            {
                ma=ma*2%mod;
            }
            if(n!=0)ma=ma*2%mod;
            cout<<ma;
        }
        return 0;
    }
    while(k>0 && *s.begin()*2<=ma)
    {
        int u=*s.begin(); s.erase(s.find(u));
        while(u*2<=ma && k>0)
        {
            k--;
            u=(u*2)%mod;
        }
        s.insert(u);
    }
    if(k==0)cout<<ma;
    else if(k<=n)
    {
        while(k--)
        {
            int u=*s.begin(); s.erase(s.find(u));
            u=(u*2)%mod;
            s.insert(u);
        }
        cout<<*s.rbegin();
    }
    else
    {
        int rem=k/n;n=k%n;
        if(n==0)cout<<process(*s.rbegin(),rem);
        else
        {
            for(int i=1;i<n;i++)
            {
                int u=*s.begin(); s.erase(s.find(u));
            }
            cout<<process(*s.begin(),rem+1)%mod;
        }
    }
}
/*
5 7
4 4 5 5 6

5 8
1 2 3 4 5

5 8
3 4 4 4 5  rem=1, n=3

5 7
3 1 4 1 5
*/
