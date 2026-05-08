#include <bits/stdc++.h>
using namespace std;
#define LL long long
int n ,s;
struct node
{
    int s,v;
}a[200005];
bool cmp(node a ,node b)
{
    if(a.v == b.v) return a.s < b.s;
    return a.v < b.v;
}
int c[200005];
int ans;
int main()
{
    int n,m;
    cin>>n>>m;
    for(int i = 1 ; i <= n ; ++i){
        cin>>a[i].s>>a[i].v;
    }
    for(int i = 1 ; i <= m ; ++i){
        cin>>c[i];
    }
    sort(a + 1 ,a + n + 1,cmp);
    sort(c + 1 ,c + m + 1);
    int ptr=n;
    for(int i=m;i>=1;i--)
    {
        while(ptr>=1&&a[ptr].s>c[i]) ptr--;
        if(ptr>=1)
        {
            ans++;
            ptr--;
        }
    }
    cout<<ans<<endl;
    return 0;
}