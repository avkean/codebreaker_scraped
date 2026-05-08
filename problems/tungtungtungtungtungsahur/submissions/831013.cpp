#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

const int MAXN = 200005;

int N, Q;
int h[MAXN];
int seg[4 * MAXN];

void build(int idx, int l, int r) {
    if (l == r) {
        seg[idx] = h[l];
        return;
    }
    int mid = (l + r) / 2;
    build(idx * 2, l, mid);
    build(idx * 2 + 1, mid + 1, r);
    seg[idx] = min(seg[idx * 2], seg[idx * 2 + 1]);
}

void update(int idx, int l, int r, int pos) {
    if (l == r) {
        seg[idx] = h[l];
        return;
    }
    int mid = (l + r) / 2;
    if (pos <= mid)
        update(idx * 2, l, mid, pos);
    else
        update(idx * 2 + 1, mid + 1, r, pos);

    seg[idx] = min(seg[idx * 2], seg[idx * 2 + 1]);
}

// find rightmost index where h[i] < X
int findRightmost(int idx, int l, int r, int X) {
    if (seg[idx] >= X) return -1; // no candidate here

    if (l == r) return l;

    int mid = (l + r) / 2;

    // try right child first (we want rightmost)
    int rightResult = findRightmost(idx * 2 + 1, mid + 1, r, X);
    if (rightResult != -1)
        return rightResult;

    return findRightmost(idx * 2, l, mid, X);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> Q;
    for (int i = 1; i <= N; i++)
        cin >> h[i];

    build(1, 1, N);

    while (Q--) {
        int type;
        cin >> type;

        if (type == 1) {
            int k;
            cin >> k;
            swap(h[k], h[k + 1]);
            update(1, 1, N, k);
            update(1, 1, N, k + 1);
        }
        else {
            int X;
            cin >> X;

            int R = findRightmost(1, 1, N, X);

            if (R == -1)
                cout << 0 << "\n";
            else
                cout << R << "\n";
        }
    }

    return 0;
}
