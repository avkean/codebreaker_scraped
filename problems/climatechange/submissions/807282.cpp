#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 1005;

ll N,M,S;
ll grid[maxn][maxn];
bool can[maxn][maxn];

ll hist[maxn];
stack<pair<ll,ll>> stk;
bool keyi(ll x){
    for(int i=0;i<N;i++) for(int j=0;j<M;j++) can[i][j] = (grid[i][j]>x);
    fill(hist,hist+M,0);
    for(int i=0;i<N;i++){
        for(int j=0;j<M;j++){
            if(can[i][j]) hist[j]++;
            else hist[j] = 0;
        }
        ll res = 0;
        for(int j=0;j<M;j++){
            ll st = j;
            while(!stk.empty() && stk.top().first>=hist[j]){
                st = stk.top().second;
                res = max(res,(j-stk.top().second)*stk.top().first);
                stk.pop();
            }
            stk.push({hist[j],st});
        }
        while(!stk.empty()){
            res = max(res,(M-stk.top().second)*stk.top().first);
            stk.pop();
        }
        if(res>=S){
            return true;
        }
    }
    return false;
}

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> M >> S;
    for(int i=0;i<N;i++) for(int j=0;j<M;j++) cin >> grid[i][j];

    ll l=0,r=1e9+5;
    while(r-l>1){
        ll mid = l+r>>1;
        if(keyi(mid)) l=mid;
        else r=mid;
    }
    cout << l << '\n';
}