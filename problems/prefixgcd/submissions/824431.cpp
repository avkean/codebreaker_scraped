#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 2e5+5;

ll N,a[maxn];
bool used[maxn];

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N;
    for(int i=1;i<=N;i++) cin >> a[i];

    sort(a+1,a+N+1,greater<ll>());
    ll cur = a[1],ptr = 1;
    used[1] = true;
    cout << cur << ' ';

    ll cnt = 0;
    for(int i=2;i<=N;i++){
        if(cur==1){
            for(;i<=N;i++) cout << "1 ";
            break;
        }
        ll cnt = 0;
        for(int j=1;j<=N;j++) if(!used[j]  && a[j]%cur==0){
            used[j] = true;
            ++cnt;
        }
        if(cnt>0){
            for(int j=0;j<cnt;j++) cout << cur << ' ';
            i += cnt-1;
            continue;
        }
        ll tmp = -1;
        ll pos = -1;
        for(int j=1;j<=N;j++) if(!used[j]){
            assert(a[j]!=cur);
            ll tmp2 = gcd(cur,a[j]);
            if(tmp2>tmp){
                tmp = tmp2;
                pos = j;
            }
        }
        assert(tmp*2<=cur);
        cur = tmp;
        used[pos] = true;
        cout << cur << ' ';
    }
}