#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MAXN = 1e6 + 5;

int parent[MAXN], sz[MAXN];
bool active[MAXN];

int find_set(int v) {
    if (v == parent[v]) return v;
    return parent[v] = find_set(parent[v]);
}

ll contribution(int x) {
    return 1LL * x * (x + 1) / 2;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int N, Q;
    cin >> N >> Q;

    vector<pair<int,int>> H(N);
    for (int i = 0; i < N; i++) {
        cin >> H[i].first;
        H[i].second = i;
    }

    vector<pair<int,int>> queries(Q);
    for (int i = 0; i < Q; i++) {
        cin >> queries[i].first;
        queries[i].second = i;
    }

    sort(H.begin(), H.end());
    sort(queries.begin(), queries.end());

    for (int i = 0; i < N; i++) {
        parent[i] = i;
        sz[i] = 0;
        active[i] = false;
    }

    vector<ll> ans(Q);
    ll cur = 0;

    int ptr = 0;

    for (auto [Y, idx] : queries) {
        while (ptr < N && H[ptr].first <= Y) {
            int i = H[ptr].second;
            ptr++;

            active[i] = true;
            parent[i] = i;
            sz[i] = 1;

            cur += 1;

            if (i > 0 && active[i - 1]) {
                int a = find_set(i);
                int b = find_set(i - 1);
                if (a != b) {
                    cur -= contribution(sz[a]);
                    cur -= contribution(sz[b]);
                    parent[a] = b;
                    sz[b] += sz[a];
                    cur += contribution(sz[b]);
                }
            }

            if (i < N - 1 && active[i + 1]) {
                int a = find_set(i);
                int b = find_set(i + 1);
                if (a != b) {
                    cur -= contribution(sz[a]);
                    cur -= contribution(sz[b]);
                    parent[a] = b;
                    sz[b] += sz[a];
                    cur += contribution(sz[b]);
                }
            }
        }

        ans[idx] = cur;
    }

    for (int i = 0; i < Q; i++) {
        cout << ans[i] << '\n';
    }

    return 0;
}