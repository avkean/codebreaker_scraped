//read sol
//orz wuhao

#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 2e5+5;

ll N,C,a[maxn];
ll fst[maxn],lb[maxn];
vector<ll> mono;
priority_queue<ll> pq;

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> C;
    for(int i=1;i<=N;i++) cin >> a[i];
    for(int i=N;i>0;i--) fst[a[i]] = i;

    for(int i=N-1;i>0;i--){
        pq.push(fst[a[i+1]]);
        while(!pq.empty() && pq.top()>i) pq.pop();
        lb[i] = (pq.empty() ? 0:pq.top());
    }

    ll ans = 0;
    for(int i=1;i<=N;i++){
        while(!mono.empty() && fst[a[mono.back()]]>fst[a[i]]){
            mono.pop_back();
        }
        if(i==fst[a[i]]) mono.push_back(i);
        ans += mono.end()-upper_bound(mono.begin(),mono.end(),lb[i]);
    }
    cout << ans << '\n';
}
