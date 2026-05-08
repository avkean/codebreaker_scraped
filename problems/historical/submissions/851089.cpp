#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Query {
    int l, r, id;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<ll> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    vector<ll> values = a;
    sort(values.begin(), values.end());
    values.erase(unique(values.begin(), values.end()), values.end());
    int D = (int)values.size();

    vector<int> b(n);
    for (int i = 0; i < n; i++) {
        b[i] = (int)(lower_bound(values.begin(), values.end(), a[i]) - values.begin());
    }

    vector<Query> q(m);
    for (int i = 0; i < m; i++) {
        int l, r;
        cin >> l >> r;
        --l; --r;
        q[i] = {l, r, i};
    }

    int B = max(1, (int)sqrt(n));
    auto mo_cmp = [&](const Query& A, const Query& Bq) {
        int blockA = A.l / B, blockB = Bq.l / B;
        if (blockA != blockB) return blockA < blockB;
        if (blockA & 1) return A.r > Bq.r;
        return A.r < Bq.r;
    };
    sort(q.begin(), q.end(), mo_cmp);

    int sizePow2 = 1;
    while (sizePow2 < D) sizePow2 <<= 1;
    vector<ll> seg(2 * sizePow2, 0);

    auto seg_add = [&](int pos, ll delta) {
        int idx = pos + sizePow2;
        seg[idx] += delta;
        for (idx >>= 1; idx >= 1; idx >>= 1) {
            seg[idx] = max(seg[idx << 1], seg[idx << 1 | 1]);
        }
    };

    auto add_pos = [&](int pos) {
        int id = b[pos];
        seg_add(id, values[id]);
    };
    auto remove_pos = [&](int pos) {
        int id = b[pos];
        seg_add(id, -values[id]);
    };

    vector<ll> ans(m);
    int L = 0, R = -1;

    for (const auto& qq : q) {
        while (L > qq.l) add_pos(--L);
        while (R < qq.r) add_pos(++R);
        while (L < qq.l) remove_pos(L++);
        while (R > qq.r) remove_pos(R--);

        ans[qq.id] = seg[1]; // maximum x*freq(x)
    }

    for (int i = 0; i < m; i++) {
        cout << ans[i] << "\n";
    }
    return 0;
}