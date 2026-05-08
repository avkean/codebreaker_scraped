#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    ll C;
    cin >> N >> C;
    vector<ll> X(N), S(N);
    for(int i = 0; i < N; i++) cin >> X[i];
    for(int i = 0; i < N; i++) cin >> S[i];

    ll lo = 0, hi = 0;
    for(int i = 0; i < N; i++){
        hi = max(hi, X[i] * S[i]);
    }

    auto can = [&](ll T)->bool{
        vector<int> must;
        for(int i = 0; i < N; i++){
            if (S[i] * X[i] > T) must.push_back(i);
        }
        int k = must.size();
        if(k == 0) return true;
        ll base = T - C * k;
        if (base < 0) return false;

        double L = -1e30, R = 1e30;
        for(int idx : must){
            double r = (double)base / S[idx];
            L = max(L, X[idx] - r);
            R = min(R, X[idx] + r);
            if (L > R) return false;
        }
        return ceil(L) <= floor(R);
    };

    ll ans = hi;
    while(lo <= hi){
        ll mid = (lo + hi) >> 1;
        if(can(mid)){
            ans = mid;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }

    cout << ans << "\n";
    return 0;
}