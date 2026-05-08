#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main(){
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    ll tc;
    cin >> tc;
    ll total = 0, ind = 1;
    while (tc--){
        ll n,k;
        cin >> n >> k;
        ll start[n+5],a[n+5];
        cin >> a[1];
        start[1] = a[1];
        ll fail = 0;
        ll ind = -1;
        for (int i=2;i<=n;i++){
            cin >> a[i];
            ll st = a[i]-a[i-1];
            if (i>k) st += start[i-k];
            if (st == -1 && ind == -1) {
                st++;
                ind = i;
            }
            else if (st == -1) fail = 1;
            if (st < -1) fail = 1;
            start[i] = st;
        }
        ll st = -a[n];
        st += start[n+1-k];
        if (st == -1 && ind == -1) {
            st++;
            ind = n+1;
        }
        else if (st == -1) fail = 1;
        if (st < -1) fail = 1;
        if (fail==1 || ind == -1) continue;
        ll left = ind-k;
        while (left >= 1 && start[left+1]>=1){
            total++;
            left -= k;
        }
        ll right = ind+k;
        while (right <= n && start[right-k]>=1){
            total++;
            right += k;
        }
        if (ind <= n) total++;
    }
    cout << total;
}