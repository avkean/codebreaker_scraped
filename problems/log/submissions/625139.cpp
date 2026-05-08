#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
#define show(x) cout << (#x) << " = " << (x) << '\n';
#define showv(x) cout << (#x) << ": "; for (auto r:x) cout << r <<" "; cout << "\n";
#define mod %1000000007;
#define mkp(x,y) make_pair(x,y)
#define showp(x) cout << x.first << " " << x.second << "\n";
#define showvp(x) cout << (#x) << ":\n"; for (auto r:x) cout << r.first <<" " << r.second << " | "; cout << "\n";
#define fito(x) for (ll i{0};i<x;i++) 
#define inpt(x) ll x; cin >> x;
#define pii pair<ll,ll>

ll res = -1;

void bs(ll l,ll r, ll sum)
{
    if (l>r) return;
    ll mid = (l+r)/2;
    ll tot = ((mid+1)*mid)/2;
    
    //cout << mid << " " << tot << " " << sum << "\n";
    
    if (sum >= tot) res = max(mid,res);
    if (tot > sum) bs(l,mid-1,sum);
    else bs(mid+1,r,sum);
}

void solve()
{
    ll n; cin >> n;
    
    bs(0, 1e10, n+1);
    
    cout << n - res + 1;
    
    
    
}

int main()
{
    cin.tie(nullptr);
    cout.tie(nullptr);
    ios::sync_with_stdio(0);
    
    ll t{1};
    while (t--) solve();
}






