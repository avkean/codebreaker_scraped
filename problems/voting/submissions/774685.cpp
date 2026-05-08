//alrdy read edi
#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 2e5+5;

ll N,m[maxn],p[maxn],pre[maxn];
vector<ll> c[maxn];
priority_queue<ll,vector<ll>,greater<ll>> pq;
void solve(){
    cin >> N;
    for(int i=0;i<N;i++) cin >> m[i] >> p[i];

    for(int i=0;i<N;i++) c[i].clear();
    for(int i=0;i<N;i++) c[m[i]].push_back(p[i]);
    pre[0] = 0;
    for(int i=1;i<N;i++) pre[i] = pre[i-1]+c[i-1].size();
    while(!pq.empty()) pq.pop();

    ll buy = 0;
    ll ans = 0;
    //make sure pre[i]+buy >= i always
    //assume front is free, if cannot, solve ltr
    //when buying, front will be freed first
    //when front free, others will chain

    for(int i=N-1;i>=0;i--){
        for(int j:c[i]) pq.push(j);
        while(pre[i]+buy<i){
            assert(!pq.empty());
            ans += pq.top();
            pq.pop();
            buy++;
        }
    }
    cout << ans << '\n';
}

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    ll t;cin >> t;
    while(t--){
        solve();
    }
}