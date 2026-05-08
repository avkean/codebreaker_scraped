#include "quality.h"
#include <bits/stdc++.h>
using namespace std;

int r, c, h, w;
vector<vector<int>> a;

int find_min(int x) {
    vector<vector<int>> more(r + 5, vector<int>(c + 5));
    for (int i = 1; i <= r; i++) {
        for (int j = 1; j <= c; j++) {
            if (a[i][j] > x) {
                more[i][j] = 1;
            }
        }
    }
    vector<vector<int>> psum_more(r + 5, vector<int>(c + 5));
    for (int i = 1; i <= r; i++) {
        for (int j = 1; j <= c; j++) {
            psum_more[i][j] = psum_more[i - 1][j] + psum_more[i][j - 1] - psum_more[i - 1][j - 1] + more[i][j];
        }
    }
    int mn = 1e9;
    for (int i = 1; i <= r; i++) {
        for (int j = 1; j <= c; j++) {
            if (i - h >= 0 && j - w >= 0) {
                mn = min(mn, psum_more[i][j] - psum_more[i - h][j] - psum_more[i][j - w] + psum_more[i - h][j - w]);
            }
        }
    }
    return mn;
}

int rectangle(int R, int C, int H, int W, int Q[3001][3001]) {
    r = R, c = C, h = H, w = W;
    a.resize(R + 5, vector<int>(C + 5));
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) a[i+1][j+1] = Q[i][j];

    int l = 1, r = R * C, ans = 1e9;
    while (l <= r) {
        int m = (l + r) / 2;
        int mn = find_min(m);
        // cout << m << " " << mn << "\n";
        if (mn == h * w / 2) {
            ans = min(ans, m);
        }

        if (mn <= h * w / 2) {
            r = m - 1;
        } else {
            l = m + 1;
        }
    }
    return ans;
}
