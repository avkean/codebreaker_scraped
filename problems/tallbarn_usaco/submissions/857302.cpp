#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ld long double
ll n, k;
ld ans, tcow;

int main(){
    cin.tie(0)->sync_with_stdio(0);
    cin>>n>>k;
    ll a[n+1];
    for(int i=1;i<=n;i++) cin>>a[i];
    ld l = 0, r = 1e12;
    for(int it=0;it<100;it++){
        ld x = (l+r)/2;
        ll sum = 0;
        for(int i=1;i<=n;i++){
            ll c = (sqrt((1+4.0*(ld)(a[i])/x))-1)/2.0;
            sum += c+1;
        }
        if(sum>=k) l = x;
        else r = x; 
    }
    for(int i=1;i<=n;i++){
        ll c = (ll)((sqrt(1+4.0*(ld)(a[i]/l))-1)/2.0);
        c++;
        ans += (ld)a[i]/c;
        tcow += c;
    }
    ans -= (k-tcow)*l;

    cout<<fixed<<setprecision(7)<<ans;
}