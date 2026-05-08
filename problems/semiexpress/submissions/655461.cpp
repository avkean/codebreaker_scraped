#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxm = 3005;

ll N,M,K,A,B,C,T,s[maxm];
ll _time[maxm][maxm];
priority_queue<array<ll,3>> pq;
void solve(){
    cin >> N >> M >> K >> A >> B >> C >> T;

    K -= M;
    for(int i=0;i<M;i++) cin >> s[i];

    ll ans = 0;
    for(int i=0;i<M-1;i++){
        ll cur_time = B*(s[i]-1);
        if(cur_time<=T){
            ll cur = min(s[i+1]-s[i],(T-cur_time)/A+1);
            ans += cur;
            if(T-cur_time-C*cur>=0){
                ll tmp = min(s[i+1]-s[i]-cur,(T-cur_time-C*cur)/A+1);
                pq.push({tmp,
                         cur_time+C*cur,
                         s[i+1]-s[i]-cur-tmp,
                });
            }
        }
    }
    for(int i=0;i<K && !pq.empty();i++){
        ll gain = pq.top()[0];
        ll cur_time = pq.top()[1];
        ll ava = pq.top()[2];
        pq.pop();

        ans += gain;
        if(T-cur_time-C*gain>=0){
            ll tmp = min(ava,(T-cur_time-C*gain)/A+1);
            pq.push({tmp,
                     cur_time+C*gain,
                     ava-tmp
            });
        }

    }
    ans += (B*(N-1)<=T);
    ans -= 1;


    cout << ans << '\n';
}

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    ll t=1;
    while(t--){
        solve();
    }
}