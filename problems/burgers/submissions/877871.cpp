#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n;
    cin >> n;
    vector<ll> x(n), a(n), b(n);
    for (auto& v : x) cin >> v;
    for (auto& v : a) cin >> v;
    for (auto& v : b) cin >> v;
    
    auto ceil_div = [](lll num, lll den) -> ll {
        // den > 0, compute ceil(num/den)
        if (num >= 0) return (ll)((num + den - 1) / den);
        else return (ll)(-((-num) / den));
    };
    
    auto floor_div = [](lll num, lll den) -> ll {
        // den > 0, compute floor(num/den)
        if (num >= 0) return (ll)(num / den);
        else return (ll)(-( (-num + den - 1) / den ));
    };
    
    auto check = [&](ll T) -> bool {
        ll lo = 0, hi = T;
        for (int i = 0; i < n; i++) {
            lll rhs = (lll)x[i] - (lll)T * b[i];
            ll d = a[i] - b[i];
            if (d == 0) {
                if ((lll)T * b[i] > x[i]) return false;
            } else if (d > 0) {
                // p <= floor(rhs / d)
                if (rhs < 0) return false;
                hi = min(hi, floor_div(rhs, d));
            } else {
                // d < 0: p >= ceil(rhs / d)
                // ceil(rhs/d) = ceil((-rhs)/(-d))
                ll bound = ceil_div(-rhs, (lll)(-d));
                lo = max(lo, bound);
            }
            if (lo > hi) return false;
        }
        return lo <= hi;
    };
    
    ll lo = 0, hi = 2e14;
    while (lo < hi) {
        ll mid = (lo + hi + 1) / 2;
        if (check(mid)) lo = mid;
        else hi = mid - 1;
    }
    
    cout << lo << "\n";
    return 0;
}