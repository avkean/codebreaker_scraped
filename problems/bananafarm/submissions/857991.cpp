#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXN = 100005;

struct Node {
    int count;
    int left, right;
} tree[MAXN * 40];

int root[MAXN];
int node_cnt = 0;

int build(int l, int r) {
    int id = ++node_cnt;
    tree[id].count = 0;
    if (l == r) return id;
    int mid = (l + r) / 2;
    tree[id].left = build(l, mid);
    tree[id].right = build(mid + 1, r);
    return id;
}

int update(int prev_id, int l, int r, int val_idx) {
    int id = ++node_cnt;
    tree[id] = tree[prev_id];
    tree[id].count++;
    if (l == r) return id;
    int mid = (l + r) / 2;
    if (val_idx <= mid) tree[id].left = update(tree[prev_id].left, l, mid, val_idx);
    else tree[id].right = update(tree[prev_id].right, mid + 1, r, val_idx);
    return id;
}

int query(int u, int v, int l, int r, int k) {
    if (l == r) return l;
    int mid = (l + r) / 2;
    int count_right = tree[tree[v].right].count - tree[tree[u].right].count;
    if (k <= count_right) return query(tree[u].right, tree[v].right, mid + 1, r, k);
    else return query(tree[u].left, tree[v].left, l, mid, k - count_right);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int N, P;
    if (!(cin >> N >> P)) return 0;
    vector<int> B(N + 1), vals;
    for (int i = 1; i <= N; i++) {
        cin >> B[i];
        vals.push_back(B[i]);
    }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int M = vals.size();
    root[0] = build(1, M);
    for (int i = 1; i <= N; i++) {
        int idx = lower_bound(vals.begin(), vals.end(), B[i]) - vals.begin() + 1;
        root[i] = update(root[i - 1], 1, M, idx);
    }
    for (int i = 0; i < P; i++) {
        int S, E, C;
        cin >> S >> E >> C;
        int ans_idx = query(root[S - 1], root[E], 1, M, C);
        cout << vals[ans_idx - 1] << "\n";
    }
    return 0;
}