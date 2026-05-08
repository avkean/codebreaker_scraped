#include <bits/stdc++.h>
using namespace std;
#define int long long 
#define pii pair <int,int> 
const int N=5e5+5;

int m,n,a[N],t[N];
vector <pii> vec;
vector <int> dp;

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> m >> n;
    for(int i=1;i<=n;i++) cin >> t[i];
    for(int i=1;i<=n;i++) cin >> a[i];
    for(int i=1;i<=n;i++) vec.push_back({a[i]+t[i],a[i]-t[i]});
    sort(vec.begin(),vec.end(),[](const pii& x,pii& y){return (x.first==y.first?x.second>y.second:x.first<y.first);});
    for(auto [_,x]:vec){
        auto it=lower_bound(dp.begin(),dp.end(),x);
        if(it==dp.end()) dp.push_back(x);
        else *it=x;
    }
    cout << dp.size();
}