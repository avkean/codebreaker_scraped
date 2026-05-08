#include <bits/stdc++.h>
using namespace std;

struct SegTree {
    int n;
    vector<int> st;

    SegTree(int sz = 0) { init(sz); }

    void init(int sz) {
        n = 1;
        while (n < sz) n <<= 1;
        st.assign(2 * n, 0);
    }

    void set_val(int p, int v) {
        p += n;
        st[p] = v;
        for (p >>= 1; p; p >>= 1) {
            st[p] = max(st[p << 1], st[p << 1 | 1]);
        }
    }

    int query(int l, int r) { // max on [l, r)
        int res = 0;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res = max(res, st[l++]);
            if (r & 1) res = max(res, st[--r]);
        }
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    vector<int> h(N + 1);
    vector<int> allVals;
    allVals.reserve(N);

    for (int i = 1; i <= N; i++) {
        cin >> h[i];
        allVals.push_back(h[i]);
    }

    sort(allVals.begin(), allVals.end());
    allVals.erase(unique(allVals.begin(), allVals.end()), allVals.end());

    int M = (int)allVals.size();

    auto getRank = [&](int x) {
        return (int)(lower_bound(allVals.begin(), allVals.end(), x) - allVals.begin());
    };

    // Store compressed value at each position
    vector<int> a(N + 1);
    vector<set<int>> pos(M);

    for (int i = 1; i <= N; i++) {
        a[i] = getRank(h[i]);
        pos[a[i]].insert(i);
    }

    SegTree seg(M);
    for (int v = 0; v < M; v++) {
        if (!pos[v].empty()) {
            seg.set_val(v, *pos[v].rbegin());
        }
    }

    while (Q--) {
        int type, x;
        cin >> type >> x;

        if (type == 1) {
            int k = x;
            if (a[k] != a[k + 1]) {
                int v1 = a[k];
                int v2 = a[k + 1];

                pos[v1].erase(k);
                pos[v1].insert(k + 1);
                seg.set_val(v1, *pos[v1].rbegin());

                pos[v2].erase(k + 1);
                pos[v2].insert(k);
                seg.set_val(v2, *pos[v2].rbegin());

                swap(a[k], a[k + 1]);
            }
        } else {
            int idx = (int)(lower_bound(allVals.begin(), allVals.end(), x) - allVals.begin());
            if (idx == 0) {
                cout << 0 << '\n';
            } else {
                cout << seg.query(0, idx) << '\n';
            }
        }
    }

    return 0;
}