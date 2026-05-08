
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll cal(ll a, ll k){
    return a*k + a * (a-1) / 2;
}

void solve(){
    int n, k;
    cin >> n >> k;
    
    int idx;
    int low = 0;
    int high = n;
    while (low <= high){
        int mid = (low + high) / 2;
        if (cal(mid, k) <= cal(n,k) - cal(mid, k)){
            idx = mid;
            low = mid + 1;
        }
        else{
            high = mid - 1;
        }
    }
    int ans = min(llabs(2*cal(idx, k) - cal(n, k)), llabs(2*cal(idx+1, k) - cal(n, k)));
    cout << ans << '\n';
}
int main(){
    int t;
    cin >> t;
    for (int i = 0; i < t; i++) solve();
}