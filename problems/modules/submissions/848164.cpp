#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main(){
	ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    ll n,k;
    cin >> n >> k;
    vector<ll> s(n),e(n),c(n);
    for (int i=0;i<n;i++){
        cin >> s[i] >> e[i] >> c[i];
    }
    vector<pair<ll,ll>> start,end;
    for (int i=0;i<n;i++){
        start.push_back({s[i],i});
        end.push_back({e[i],i});
    }
    sort(start.begin(),start.end());
    sort(end.begin(),end.end());
    ll dp[n][2];
    ll l=-1,r=1e9;
    while (l<r){
        ll m = (l+r+1)>>1;
        vector<ll> back(n,-1);
        ll idx = -1;
        for (int i=0;i<n;i++){
            while (start[i].first - m >= end[idx+1].first) idx++;
            if (idx != -1) back[start[i].second] = end[idx].second;
            else back[start[i].second] = -1;
        }
        dp[end[0].second][0] = 0;
        dp[end[0].second][1] = c[end[0].second];
        for (int i=1;i<n;i++){
            ll v = end[i].second;
            dp[v][0] = max(dp[end[i-1].second][0],dp[end[i-1].second][1]);
            dp[v][1] = c[v];
            if (back[v] != -1) dp[v][1] += max(dp[back[v]][0],dp[back[v]][1]);
        }
        if (max(dp[end[n-1].second][0],dp[end[n-1].second][1]) >= k) l=m;
        else r=m-1;
    }
    cout << l;
}