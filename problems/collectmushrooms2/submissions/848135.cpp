#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
struct Node {
    int maxVal;
    int pos;
};

int N, M;
int D[200005];
Node tree[800005];

Node merge(Node left, Node right) {
    if (left.maxVal >= right.maxVal) {
        return left;
    }
    return right;
}

void build(int node, int start, int end) {
    if (start == end) {
        tree[node] = {D[start], start};
        return;
    }
    int mid = (start + end) / 2;
    build(2 * node, start, mid);
    build(2 * node + 1, mid + 1, end);
    tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
}

void update(int node, int start, int end, int idx, int val) {
    if (start == end) {
        tree[node].maxVal = val;
        return;
    }
    int mid = (start + end) / 2;
    if (idx <= mid) update(2 * node, start, mid, idx, val);
    else update(2 * node + 1, mid + 1, end, idx, val);
    tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
}

Node query(int node, int start, int end, int l, int r) {
    if (r < start || end < l) {
        return {-1, -1};
    }
    if (l <= start && end <= r) {
        return tree[node];
    }
    int mid = (start + end) / 2;
    Node p1 = query(2 * node, start, mid, l, r);
    Node p2 = query(2 * node + 1, mid + 1, end, l, r);
    return merge(p1, p2);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    if (!(cin >> N >> M)) return 0;

    for (int i = 0; i < N; i++) {
        cin >> D[i];
    }

    build(1, 0, N - 1);

    for (int i = 0; i < M; i++) {
        int A, B;
        cin >> A >> B;
        
        Node result = query(1, 0, N - 1, A, B);
        
        if (result.maxVal <= -1) {
            cout << -1 << "\n";
        } else {
            cout << result.maxVal << "\n";
            update(1, 0, N - 1, result.pos, -1);
        }
    }

    return 0;
}