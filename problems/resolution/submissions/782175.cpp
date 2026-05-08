#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main(){
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    ll n;
    cin >> n;
    ll pref[n+5];
    pref[0] = 0;
    for (int i=0;i<n;i++){
        ll c;
        cin >> c;
        pref[i+1] = pref[i]+c;
    }
    ll dp[n+5];
    vector<pair<ll,ll>> mono; //start pos, length
    for (int i=1;i<=n;i++){
        ll b;
        cin >> b;
        dp[i] = 1e15;
        if (b==0) continue;
        if (!mono.empty() && mono.back().second >= b) continue;
        while (!mono.empty() && mono.back().first >= i-b+1){
            mono.pop_back();
        }
        mono.push_back({i-b+1,b});
        ll ind = mono.size()-1;
        for (int j=i-b+1;j>=1;j--){
            while (ind > 0 && mono[ind-1].first >= j) ind--;
            if (ind==0) dp[i] = min(dp[i],pref[j+b-1]-pref[j-1]);
            else dp[i] = min(dp[i],pref[j+b-1]-pref[j-1]+dp[mono[ind-1].first+mono[ind-1].second-1]);
        }
    }
    if (mono.empty()) cout << 0;
    else cout << dp[mono.back().first+mono.back().second-1];
}