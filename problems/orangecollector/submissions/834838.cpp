#include <bits/stdc++.h>

using namespace std;

void Init()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
}

typedef long long ll;
int n;
const int maxn=1e5+5;
ll maxc=1e5;
ll dp[maxn];
ll st[4*maxn][20];

void update(int id,int l,int r,int x,ll val,int k)
{
    if (x<l||r<x)   return;
    if (l==r)
    {
        st[id][k]=max(st[id][k],val);
        return;
    }
    int m=(l+r)/2;
    update(2*id,l,m,x,val,k);
    update(2*id+1,m+1,r,x,val,k);
    st[id][k]=max(st[2*id][k],st[2*id+1][k]);
}

ll get(int id,int l,int r,int u,int v,int k)
{
    if (r<u||v<l)   return 0;
    if (u<=l&&r<=v) return st[id][k];
    int m=(l+r)/2;
    return max(get(2*id,l,m,u,v,k),get(2*id+1,m+1,r,u,v,k));
}

void xuly(ll x,ll val)
{
    for (int i=0;i<=17;i++)
    {
        if (x&(1<<i))
            update(1,1,maxc,x,val,i);
    }
}

void Input()
{
    cin>>n;
    for (int i=1;i<=n;i++)
    {
        ll a,c,l,r;
        cin>>a>>c>>l>>r;
        for (int j=0;j<=17;j++)
            if (c&(1<<j))
                dp[i]=max(dp[i],get(1,1,maxc,l,r,j));
        dp[i]+=a;
        xuly(c,dp[i]);
    }

}

void Bai()
{
    ll ans=0;
    for (int i=1;i<=n;i++)  ans=max(ans,dp[i]);
        cout<<ans;
}


int main()
{
    Init();
    Input();
    Bai();
    return 0;
}
