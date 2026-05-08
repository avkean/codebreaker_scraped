#include <bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i,s,n) for(int i=s;i<=n;i++)
#define vi vector<int>
#define pb push_back

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    int n,m;
    cin>>n>>m;
    vi a(n+1), b;
    rep(i,1,n) cin>>a[i];
    rep(i,1,n){
        if(a[i] <= i*m){
            b.pb(a[i] - i*m);
        }
    }
    vi lis;
    for(int x : b){
        x = -x;
        auto it = upper_bound(lis.begin(), lis.end(), x);
        if(it==lis.end()) lis.pb(x);
        else *it = x;
    }
    cout<<n - lis.size();
}
