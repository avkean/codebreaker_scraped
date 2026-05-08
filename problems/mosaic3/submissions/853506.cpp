#include <bits/stdc++.h>
using namespace std;

static inline int nor_bit(int a, int b) {
    return (a == 0 && b == 0) ? 1 : 0;
}

vector<int> mosaic3(vector<int> X, vector<int> Y, vector<int> P,
                    vector<int> R, vector<int> C) {
    int N = (int)X.size();
    int Q = (int)R.size();

    int LOG = 1;
    while ((1 << LOG) <= N) ++LOG;

    vector<int> depth(N, 0);
    vector<vector<int>> up(LOG, vector<int>(N, 0));
    up[0][0] = 0;
    for (int i = 1; i < N; ++i) {
        depth[i] = depth[P[i]] + 1;
        up[0][i] = P[i];
    }
    for (int k = 1; k < LOG; ++k) {
        for (int i = 0; i < N; ++i) {
            up[k][i] = up[k - 1][up[k - 1][i]];
        }
    }

    auto ancestor = [&](int u, int dist) {
        for (int k = 0; dist > 0; ++k, dist >>= 1) {
            if (dist & 1) u = up[k][u];
        }
        return u;
    };

    // row1[y][v] = answer for (u, v) when depth(u)=1 and Y[u]=y
    vector<vector<int>> row1(2, vector<int>(N, 0));
    for (int y1 = 0; y1 <= 1; ++y1) {
        row1[y1][0] = y1;
        for (int v = 1; v < N; ++v) {
            row1[y1][v] = nor_bit(X[v], row1[y1][P[v]]);
        }
    }

    // row2[y1][y2][v] = answer for (u, v) when depth(u)=2,
    // Y[parent(u)]=y1 and Y[u]=y2
    vector<vector<vector<int>>> row2(2, vector<vector<int>>(2, vector<int>(N, 0)));
    for (int y1 = 0; y1 <= 1; ++y1) {
        for (int y2 = 0; y2 <= 1; ++y2) {
            row2[y1][y2][0] = y2;
            for (int v = 1; v < N; ++v) {
                row2[y1][y2][v] = nor_bit(row1[y1][v], row2[y1][y2][P[v]]);
            }
        }
    }

    // col1[x][u] = answer for (u, v) when depth(v)=1 and X[v]=x
    vector<vector<int>> col1(2, vector<int>(N, 0));
    for (int x1 = 0; x1 <= 1; ++x1) {
        col1[x1][0] = x1;
        for (int u = 1; u < N; ++u) {
            col1[x1][u] = nor_bit(col1[x1][P[u]], Y[u]);
        }
    }

    // col2[x1][x2][u] = answer for (u, v) when depth(v)=2,
    // X[parent(v)]=x1 and X[v]=x2
    vector<vector<vector<int>>> col2(2, vector<vector<int>>(2, vector<int>(N, 0)));
    for (int x1 = 0; x1 <= 1; ++x1) {
        for (int x2 = 0; x2 <= 1; ++x2) {
            col2[x1][x2][0] = x2;
            for (int u = 1; u < N; ++u) {
                col2[x1][x2][u] = nor_bit(col2[x1][x2][P[u]], col1[x1][u]);
            }
        }
    }

    vector<int> ans(Q);
    for (int k = 0; k < Q; ++k) {
        int u = R[k];
        int v = C[k];

        // While both depths are at least 3, we can move both to their parents.
        int shrink = min(depth[u], depth[v]) - 2;
        if (shrink > 0) {
            u = ancestor(u, shrink);
            v = ancestor(v, shrink);
        }

        if (depth[u] == 0) {
            ans[k] = X[v];
        } else if (depth[v] == 0) {
            ans[k] = Y[u];
        } else if (depth[u] == 1) {
            ans[k] = row1[Y[u]][v];
        } else if (depth[u] == 2) {
            ans[k] = row2[Y[P[u]]][Y[u]][v];
        } else if (depth[v] == 1) {
            ans[k] = col1[X[v]][u];
        } else {
            ans[k] = col2[X[P[v]]][X[v]][u];
        }
    }
    return ans;
}
