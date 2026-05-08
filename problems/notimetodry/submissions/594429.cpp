#include <bits/stdc++.h>

using namespace std;

#define int long long

struct FenwickTree {
    int n;
    vector<int> t;

    FenwickTree(int n) : n(n), t(n) {}

    int lsb(int x) {
        return x & -x;
    }

    void update(int p, int x) {
        while (p <= n) {
            t[p] += x;
            p += lsb(p);
        }
    }

    int query(int p) {
        int ans = 0;
        while (p > 0) {
            ans += t[p];
            p -= lsb(p);
        }
        return ans;
    }

    int query(int l, int r) {
        return query(r) - query(l - 1);
    }
};

struct Query {
    int l, r, id;
    bool operator<(Query other) {
        return r < other.r;
    }
};

void solve() {
    int n, q;
    cin >> n >> q;

    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    vector<Query> queries(q);
    vector<int> ans(q);
    for (int i = 0; i < q; i++) {
        cin >> queries[i].l >> queries[i].r;
        queries[i].id = i;
    }

    sort(queries.begin(), queries.end());
    stack<pair<int, int>> st;
    FenwickTree ft(n + 1);

    for (int i = 1, qi = 0; i <= n; i++) {
        while (st.size() && st.top().first > a[i]) {
            st.pop();
        }
        if (st.size() && st.top().first == a[i]) {
            ft.update(st.top().second, -1);
            st.pop();
        }
        ft.update(i, 1);
        st.push({a[i], i});
        while (qi < q && queries[qi].r == i) {
            ans[queries[qi].id] = ft.query(queries[qi].l, queries[qi].r);
            qi++;
        }
    }

    for (int i = 0; i < q; i++) {
        cout << ans[i] << "\n";
    }
}

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    solve();
    return 0;
}
