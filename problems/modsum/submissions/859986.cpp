#include <bits/stdc++.h>
using namespace std;
#define int long long 
const int N=1005;

int n,l[N],r[N];

int rec(int idx,int sum){
    if(idx==n) return (sum*sum*sum*sum+2*sum*sum)%5+1;
    int res=0;
    for(int i=l[idx+1];i<=r[idx+1];i++) res+=rec(idx+1,sum+i);
    return res;
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> n;
    for(int i=1;i<=n;i++) cin >> l[i] >> r[i];
    cout << rec(0,0);
}