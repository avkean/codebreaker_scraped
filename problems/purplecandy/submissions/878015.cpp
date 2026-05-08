#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define fi first
#define se second

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n,k;cin>>n>>k;
    ll arr[n];
    for(int i=0;i<n;i++)cin>>arr[i];
    deque<pair<ll, ll>>dq; //value, idx
    dq.push_back({0, 0});
    ll ans=1e18;
    for(int i=0;i<n;i++){
        while(!dq.empty() && dq.front().se <= i-k) dq.pop_front();
        ll mn = dq.front().fi+arr[i];
        while(!dq.empty() && dq.back().fi>=mn) dq.pop_back();
        dq.push_back({mn, i+1});
        if(i>=n-k)ans = min(mn, ans);
    }
    cout<<ans;
}