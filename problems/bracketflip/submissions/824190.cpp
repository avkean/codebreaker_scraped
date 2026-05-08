#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    string S;
    cin >> N >> S;

    if (N % 2 != 0) {                 // CBS must have even length
        cout << 0 << "\n";
        return 0;
    }

    vector<ll> P(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        P[i] = P[i - 1] + (S[i - 1] == '(' ? 1 : -1);
    }

    // total sum must be even to be able to reach 0 after flipping one interval
    if (P[N] % 2 != 0) {
        cout << 0 << "\n";
        return 0;
    }
    ll inc = P[N] / 2;

    // earliest position where prefix becomes negative (prefixes before L are unchanged)
    int firstBad = N;
    for (int i = 1; i <= N; i++) {
        if (P[i] < 0) { firstBad = i; break; }
    }

    vector<ll> sufMin(N + 2, (ll)4e18);
    sufMin[N] = P[N];
    for (int i = N - 1; i >= 0; --i) sufMin[i] = min(P[i], sufMin[i + 1]);

    vector<char> goodR(N + 1, 0);
    for (int R = 1; R <= N; R++) {
        goodR[R] = (R == N) || (sufMin[R + 1] >= P[N]);
    }

    int LOG = 1;
    while ((1 << LOG) <= (N + 1)) LOG++;
    vector<vector<ll>> st(LOG, vector<ll>(N + 1));
    for (int i = 0; i <= N; i++) st[0][i] = P[i];
    for (int k = 1; k < LOG; k++) {
        for (int i = 0; i + (1 << k) <= (N + 1); i++) {
            st[k][i] = max(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
        }
    }

    auto range_max = [&](int l, int r) -> ll {
        if (l > r) return LLONG_MIN;
        int len = r - l + 1;
        int k = 31 - __builtin_clz(len);
        return max(st[k][l], st[k][r - (1 << k) + 1]);
    };

    unordered_map<ll, vector<int>> pos;
    pos.reserve((size_t)N * 2);
    pos.max_load_factor(0.7f);
    for (int R = 1; R <= N; R++) {
        if (goodR[R]) pos[P[R]].push_back(R);
    }

    ll ans = 0;

    for (int L = 1; L <= firstBad; L++) {
        ll base = P[L - 1];

        int low = L, high = N, limit = L - 1;
        while (low <= high) {
            int mid = (low + high) >> 1;
            if (range_max(L, mid) <= 2 * base) {
                limit = mid;
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }

        int lo = L, hi = limit;
        if (lo > hi) continue;

        ll target = base + inc;
        auto it = pos.find(target);
        if (it == pos.end()) continue;

        const auto &v = it->second;
        ans += (ll)(upper_bound(v.begin(), v.end(), hi) - lower_bound(v.begin(), v.end(), lo));
    }

    cout << ans << "\n";
    return 0;
}
