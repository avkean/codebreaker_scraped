#include <bits/stdc++.h>
#include "festival.h"

using namespace std;
using ll = long long;

struct coupon {
    ll P;
    ll T;
    ll idx;

    bool operator<(const coupon& other) {
        if (T == 1 && other.T == 1) {
            return P < other.P;
        }

        return P * other.T + other.P < other.P * T + P;
    }
};

const ll LIM = 2e14;
const int maxn = 2e5 + 5, lgn = 60;
pair<ll, ll> dp[maxn][lgn];

vector<int> max_coupons(int A, vector<int> P, vector<int> T) {
    vector<coupon> v;
    int n = P.size();

    v.push_back(coupon{0, 0, 0});
    for (int i = 0; i < n; i++) {
        v.push_back(coupon{(ll) P[i] * T[i], T[i], i});
    }

    sort(v.begin() + 1, v.end());

    ll cur = A;

    vector<int> ans;
    int idx = v.size();

    for (int i = 1; i <= n; i++) {
        const auto& c = v[i];

        if (cur >= LIM) {
            ans.push_back(c.idx);
            continue;
        }

        ll nA = cur * c.T - c.P;
        if (nA >= cur) {
            cur = nA;
            ans.push_back(c.idx);
        }

        else {
            idx = i;
            break;
        }
    }

    for (int i = 0; i <= n; i++) {
        for (int j = 0; j < lgn; j++) {
            dp[i][j] = {-1, -1};
        }
    }

    dp[idx - 1][0] = {cur, -1};

    // cout << cur << " " << idx << '\n';

    int idx2 = n + 1;

    for (int i = idx; i <= n; i++) {
        auto [P, T, id] = v[i];

        if (T == 1) {
            idx2 = i;
            break;
        }

        for (int j = 0; j < lgn; j++) {
            dp[i][j] = dp[i - 1][j];
        }

        for (int j = 0; j < lgn - 1; j++) {
            auto [p, pid] = dp[i - 1][j];
            ll np = p * T - P;
            if (np < 0) {
                continue;
            }

            dp[i][j + 1] = max(dp[i][j + 1], {np, i});
        }
    }

    vector<ll> psum = {0};
    for (int i = idx2; i <= n; i++) {
        psum.push_back(psum.back());
        psum.back() += v[i].P;
    }

    int tar = 0;
    int cmax = 0;
    for (int j = 0; j < lgn; j++) {
        ll val = dp[idx2 - 1][j].first;
        if (val >= 0) {
            auto num = upper_bound(psum.begin(), psum.end(), val) - psum.begin() - 1;
            if (num + j >= cmax) {
                cmax = num + j;
                tar = j;
            }
        }
    }

    vector<int> rans;

    {
        ll val = dp[idx2 - 1][tar].first;
        auto num = upper_bound(psum.begin(), psum.end(), val) - psum.begin() - 1;

        for (int i = idx2 + num - 1; i >= idx2; i--) {
            rans.push_back(v[i].idx);
        }
    }

    int ci = dp[idx2 - 1][tar].second;
    while (tar > 0) {
        rans.push_back(v[ci].idx);

        ci = dp[ci - 1][tar - 1].second;
        tar--;
    }

    reverse(rans.begin(), rans.end());
    for (auto it : rans) {
        ans.push_back(it);
    }

    return ans;
}
