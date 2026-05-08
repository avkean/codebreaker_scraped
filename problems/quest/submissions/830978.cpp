#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll INF = (1LL<<62);

ll seg(int p, int q, int n, int opt){ // opt: 0 none, 1 visit 1, 2 visit n, 3 visit both
    if(opt==0) return llabs((ll)p-q);
    if(opt==1) return llabs((ll)p-1) + llabs((ll)q-1);
    if(opt==2) return llabs((ll)p-n) + llabs((ll)q-n);
    ll a = llabs((ll)p-1) + llabs((ll)q-n);
    ll b = llabs((ll)p-n) + llabs((ll)q-1);
    return (ll)(n-1) + min(a,b);
}

ll finish_len(int p, int n, int opt){ // after last prayer, no fixed end
    if(opt==0) return 0;
    if(opt==1) return llabs((ll)p-1);
    if(opt==2) return llabs((ll)p-n);
    return (ll)(n-1) + min(llabs((ll)p-1), llabs((ll)p-n));
}

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, m, s;
    ll T;
    cin >> n >> m >> s >> T;

    vector<ll> d(m);
    vector<int> c(m);
    for(int i=0;i<m;i++) cin >> d[i];
    for(int i=0;i<m;i++) cin >> c[i];

    vector<pair<ll,int>> v(m);
    for(int i=0;i<m;i++) v[i]={d[i],c[i]};
    sort(v.begin(), v.end());

    vector<ll> day(m+1);
    vector<int> city(m+1);
    day[0]=0; city[0]=s;
    for(int i=1;i<=m;i++){
        day[i]=v[i-1].first;
        city[i]=v[i-1].second;
    }

    ll dp[4], ndp[4];
    for(int k=0;k<4;k++) dp[k]=INF;
    dp[0]=0;

    for(int i=0;i<m;i++){
        for(int k=0;k<4;k++) ndp[k]=INF;
        int p=city[i], q=city[i+1];
        ll g=day[i+1]-day[i];

        for(int mask=0; mask<4; mask++){
            if(dp[mask]==INF) continue;
            for(int opt=0; opt<4; opt++){
                ll L = seg(p,q,n,opt);
                ll add = max(0LL, L-g);
                ndp[mask|opt] = min(ndp[mask|opt], dp[mask] + add);
            }
        }
        for(int k=0;k<4;k++) dp[k]=ndp[k];
    }

    ll gend = T - day[m];
    int p = city[m];

    ll ans = INF;
    for(int mask=0; mask<4; mask++){
        if(dp[mask]==INF) continue;
        for(int opt=0; opt<4; opt++){
            if( (mask|opt) != 3 ) continue; // must have visited both ends
            ll L = finish_len(p,n,opt);
            ll add = max(0LL, L-gend);
            ans = min(ans, dp[mask] + add);
        }
    }

    cout << ans << "\n";
}