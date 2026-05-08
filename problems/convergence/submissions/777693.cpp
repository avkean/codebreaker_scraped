#include <bits/stdc++.h>

using namespace std;

const int MAXN = 500005;

int N, Q;
long long A[MAXN];
vector<long long> coords;
int compressed_A[MAXN];

struct Node {
    int count;
    long long sum;
    int left, right;
} tree[MAXN * 25];

int root_values[MAXN];
int node_cnt = 0;

int build(int l, int r) {
    int id = ++node_cnt;
    tree[id].count = 0;
    tree[id].sum = 0;
    tree[id].left = tree[id].right = 0;
    if (l == r) return id;
    int mid = l + (r - l) / 2;
    tree[id].left = build(l, mid);
    tree[id].right = build(mid + 1, r);
    return id;
}

int update(int prev_node, int l, int r, int pos, long long val) {
    int id = ++node_cnt;
    tree[id] = tree[prev_node];
    tree[id].count++;
    tree[id].sum += val;
    if (l == r) return id;
    int mid = l + (r - l) / 2;
    if (pos <= mid) tree[id].left = update(tree[prev_node].left, l, mid, pos, val);
    else tree[id].right = update(tree[prev_node].right, mid + 1, r, pos, val);
    return id;
}

// Sum of K smallest values
long long query_sum_k(int node, int l, int r, int k) {
    if (k <= 0) return 0;
    if (tree[node].count <= k) return tree[node].sum;
    if (l == r) return (long long)k * coords[l-1];
    int mid = l + (r - l) / 2;
    int left_cnt = tree[tree[node].left].count;
    if (k <= left_cnt) return query_sum_k(tree[node].left, l, mid, k);
    else return tree[tree[node].left].sum + query_sum_k(tree[node].right, mid + 1, r, k - left_cnt);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    if (!(cin >> N)) return 0;

    coords.reserve(N);
    for (int i = 1; i <= N; i++) {
        cin >> A[i];
        coords.push_back(A[i]);
    }

    sort(coords.begin(), coords.end());
    coords.erase(unique(coords.begin(), coords.end()), coords.end());

    int M = coords.size();
    for (int i = 1; i <= N; i++) {
        compressed_A[i] = lower_bound(coords.begin(), coords.end(), A[i]) - coords.begin() + 1;
    }

    root_values[0] = build(1, M);
    for (int i = 1; i <= N; i++) {
        root_values[i] = update(root_values[i - 1], 1, M, compressed_A[i], A[i]);
    }

    cin >> Q;
    long long t = 0;

    while (Q--) {
        int type;
        cin >> type;
        if (type == 1) {
            t++;
        } else {
            int l, r;
            cin >> l >> r;
            
            int idx_r = min((long long)N, r + t);
            int idx_l = min((long long)N, l - 1 + t);
            
            long long sum_r = query_sum_k(root_values[idx_r], 1, M, r);
            long long sum_l = query_sum_k(root_values[idx_l], 1, M, l - 1);
            
            cout << sum_r - sum_l << "\n";
        }
    }
}
