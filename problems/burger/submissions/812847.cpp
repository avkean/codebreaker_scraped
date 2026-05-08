#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 105;

ll K,d[maxn];
void solve(ll tcnum){
    cin >> K;
    for(int i=0;i<K;i++) cin >> d[i];
    sort(d,d+K);
    ll ptr = 0,ans = 0;
    if(K%2==0){
        for(int i=0;i<K/2;i++){
            ans += (d[ptr]-i)*(d[ptr]-i);
            ptr++;
            ans += (d[ptr]-i)*(d[ptr]-i);
            ptr++;
        }
    }
    else{
        for(int i=0;i<(K-1)/2;i++){
            ans += (d[ptr]-i)*(d[ptr]-i);
            ptr++;
            ans += (d[ptr]-i)*(d[ptr]-i);
            ptr++;
        }
        ans += (d[ptr]-(K-1)/2)*(d[ptr]-(K-1)/2);
    }
    cout << "Case #" << tcnum << ": " << ans << '\n';
}

int main() {
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    ll t;cin >> t;
    for(int i=1;i<=t;i++){
        solve(i);
    }
}