#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 5e6+5;
const ll maxh = 2e7+5;

ll N,X,Y,Z,h[maxn];
ll bl[maxn],pre[maxn];
stack<ll> mono;
ll dp[maxn];
int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> X >> Y >> Z;
    for(int i=1;i<=N;i++) cin >> h[i];

    memset(bl,-1,sizeof(bl));
    for(int i=1;i<=N;i++){
        while(!mono.empty() && h[mono.top()]<h[i]){
            mono.pop();
        }
        if(!mono.empty() && h[mono.top()]==h[i]) bl[i] = mono.top();
        mono.push(i);
    }
    for(int i=1;i<=N;i++) pre[i] = pre[i-1]+h[i];

    for(int i=2;i<=N;i++){
        dp[i] = dp[i-1]+X*llabs(h[i]-h[i-1]);
        if(bl[i]!=-1){
            ll T = h[i]*(i-bl[i]-1)-(pre[i-1]-pre[bl[i]]);
            dp[i] = min(dp[i],
        dp[bl[i]]+Y*T+Z*(i-bl[i]));
        }
    }
    cout << dp[N] << '\n';
}