#include<bits/stdc++.h>
using namespace std;
#define int long long
int parent[100001];
int power[100001];

void init(int n)
{
    for(int i = 1; i <= n; ++i)
    {
        parent[i] = i;
    }
}

int findroot(int a)
{
    if(parent[a] == a)
    {
        return a;
    }
    return parent[a] = findroot(parent[a]);
}

int onion(int a, int b)
{
    int pa = findroot(a);
    int pb = findroot(b);
    if(pa == pb)
    {
        return -1;
    }
    if(power[pa] > power[pb])
    {
        parent[pb] = pa;
        return pa;
    }
    parent[pa] = pb;
    return pb;
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int n,m;
    cin>>n>>m;
    init(n);
    int p;
    for(int i = 1; i <= n; ++i)
    {
        cin>>p;
        power[i] = p;
    }
    int a,b;
    for(int i = 0; i < m; ++i)
    {
        cin>>a>>b;
        cout<<onion(a,b)<<endl;
    }
}
