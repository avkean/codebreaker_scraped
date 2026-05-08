#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF = 1e18;

// Cost to travel from c1 to c2 in 'gap' days while covering [L, R]
// L <= min(c1,c2), R >= max(c1,c2)
ll segment_cost(ll c1, ll c2, ll gap, ll L, ll R) {
    ll opt1 = (c1 - L) + (R - L) + (R - c2);
    ll opt2 = (R - c1) + (R - L) + (c2 - L);
    ll dist = min(opt1, opt2);
    return max(0LL, dist - gap);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    ll N, M, S, T;
    cin >> N >> M >> S >> T;
    
    vector<pair<ll,ll>> checkpoints;
    checkpoints.push_back({0, S});
    
    vector<ll> D(M), C(M);
    for (int i = 0; i < M; i++) cin >> D[i];
    for (int i = 0; i < M; i++) cin >> C[i];
    
    for (int i = 0; i < M; i++) {
        checkpoints.push_back({D[i], C[i]});
    }
    
    sort(checkpoints.begin(), checkpoints.end());
    
    int K = checkpoints.size();
    
    vector<array<array<ll,2>,2>> dp(K, {{{INF, INF}, {INF, INF}}});
    
    ll s = checkpoints[0].second;
    int vl0 = (s == 1) ? 1 : 0;
    int vr0 = (s == N) ? 1 : 0;
    dp[0][vl0][vr0] = 0;
    
    for (int i = 0; i < K-1; i++) {
        ll d1 = checkpoints[i].first, c1 = checkpoints[i].second;
        ll d2 = checkpoints[i+1].first, c2 = checkpoints[i+1].second;
        ll gap = d2 - d1;
        
        for (int vl = 0; vl < 2; vl++) {
            for (int vr = 0; vr < 2; vr++) {
                if (dp[i][vl][vr] == INF) continue;
                ll base = dp[i][vl][vr];
                
                for (int el = 0; el < 2; el++) {
                    for (int er = 0; er < 2; er++) {
                        ll L = el ? 1 : min(c1, c2);
                        ll R = er ? N : max(c1, c2);
                        
                        ll cost = segment_cost(c1, c2, gap, L, R);
                        
                        int nvl = vl || el;
                        int nvr = vr || er;
                        
                        ll ncost = base + cost;
                        if (ncost < dp[i+1][nvl][nvr]) {
                            dp[i+1][nvl][nvr] = ncost;
                        }
                    }
                }
            }
        }
    }
    
    // After last checkpoint, handle remaining days
    ll last_c = checkpoints[K-1].second;
    ll last_d = checkpoints[K-1].first;
    ll remaining = T - last_d;
    
    ll ans = INF;
    
    for (int vl = 0; vl < 2; vl++) {
        for (int vr = 0; vr < 2; vr++) {
            if (dp[K-1][vl][vr] == INF) continue;
            ll base = dp[K-1][vl][vr];
            
            if (vl && vr) {
                ans = min(ans, base);
                continue;
            }
            
            // Need to also cover: if !vl need city 1, if !vr need city N
            // End anywhere, have 'remaining' free moves
            ll dist;
            bool need_l = !vl, need_r = !vr;
            if (need_l && need_r) {
                ll opt1 = (last_c - 1) + (N - 1); // go left to 1 then right to N
                ll opt2 = (N - last_c) + (N - 1); // go right to N then left to 1
                dist = min(opt1, opt2);
            } else if (need_l) {
                dist = last_c - 1;
            } else {
                dist = N - last_c;
            }
            
            ll cost = max(0LL, dist - remaining);
            ans = min(ans, base + cost);
        }
    }
    
    cout << ans << "\n";
    return 0;
}