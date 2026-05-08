#include <bits/stdc++.h>
#include "worldmap.h"

using namespace std;

vector<vector<int>> v;
vector<vector<int>> back;
vector<vector<int>> child;
vector<vector<int>> depthNodes;
vector<int> depth;
vector<int> depthCnt;
vector<int> maxDepth;

vector<bool> isLeft;
vector<int> w, h;
vector<int> backPos; // 0 for none, 1 for up, 2 for right

void init(int N) {
    v.clear(), back.clear(), child.clear();
    v.resize(N + 1), back.resize(N + 1), child.resize(N + 1);

    depth.clear(), depth.resize(N + 1, 0);
    depthCnt.clear(), depthCnt.resize(N + 1, 0);
    maxDepth.clear(), maxDepth.resize(N + 1, 0);
    isLeft.clear(), isLeft.resize(N + 1, 0);
    depthNodes.clear(), depthNodes.resize(N + 1);
    w.clear(), w.resize(N + 1, 0);
    h.clear(), h.resize(N + 1, 0);
    backPos.clear(), backPos.resize(N + 1, 0);
}

void dfs(int x, int par) {
    depth[x] = depth[par] + 1;
    depthNodes[depth[x]].push_back(x);
    depthCnt[depth[x]]++;
    maxDepth[x] = depth[x];

    for (auto it : v[x]) {
        if (it == par) continue;
        if (depth[it] > depth[x]) {
            back[x].push_back(it);
        } else if (depth[it] == 0) {
            child[x].push_back(it);
            dfs(it, x);
            maxDepth[x] = max(maxDepth[x], maxDepth[it]);
        }
    }

    sort(child[x].begin(), child[x].end(), [&](int a, int b) { return maxDepth[a] > maxDepth[b]; });
}

void computeSizes(int N) {
    int maxd = 0;
    for (int i = 1; i <= N; i++) {
        maxd = max(maxd, depth[i]);
    }

    int numR = maxd / 2;

    for (int d = maxd; d >= 1; d--) {
        int maxh = 1;

        int backP = 0;
        
        for (auto x : depthNodes[d]) {
            if (child[x].empty()) {
                w[x] = h[x] = 1;
                continue;
            }

            int wsum = 1;
            for (auto ch : child[x]) {
                wsum += w[ch] + 1;
            }

            if (isLeft[x]) {
                wsum--;
            }

            w[x] = wsum;

            h[x] = h[child[x][0]] + 1;

            if (!back[x].empty()) {
                if (depthNodes[d].size() == 1 && h[x] >= w[x] && numR > 0) {
                    w[x] += 2;
                    numR--;
                    backP = 2;
                } else {
                    h[x] += 2;
                    backP = 1;
                }
            }

            maxh = max(maxh, h[x]);
        }

        for (auto x : depthNodes[d]) {
            h[x] = maxh;
            backPos[x] = backP;
        }
    }
}

void construct_map(int N, vector<vector<int>>& ans, int x, int H, int L, int R) {
    int nH = H - 1;
    if (backPos[x] == 1) {
        nH -= 2;
    }

    int stL = L + 1;
    if (isLeft[x]) {
        stL--;
    }

    int curL = stL;

    for (auto it : child[x]) {
        construct_map(N, ans, it, nH, curL, curL + w[it] - 1);
        for (int i = 0; i <= nH; i++) {
            ans[i][curL + w[it]] = x;
        }
        curL += w[it] + 1;
    }

    // Left boundary
    if (!isLeft[x]) {
        for (int i = 0; i <= H; i++) {
            ans[i][L] = x;
        }
    }

    // Right boundary
    for (int i = 0; i <= H; i++) {
        ans[i][R] = x;
    }

    // Top boundary
    for (int i = L; i <= R; i++) {
        ans[H][i] = x;
    }

    vector<bool> isBack(N + 1, false);
    for (auto it : back[x]) {
        isBack[it] = true;
    }

    if (backPos[x] == 1) {
        for (int i = L; i <= R; i++) {
            ans[H - 2][i] = x;
        }
        for (int i = stL; i <= R - 1; i++) {
            int val = isBack[ans[0][i]] ? ans[0][i] : x;
            ans[H - 1][i] = val;
        }
        ans[H - 1][R] = x;
    } else if (backPos[x] == 2) {
        for (int i = 0; i <= H; i++) {
            ans[i][R] = x;
        }
        for (int i = stL; i <= R - 3; i++) {
            int val = isBack[ans[0][i]] ? ans[0][i] : x;
            ans[i - stL][R - 1] = val;
        }
        for (int i = R - stL - 2; i < H; i++) {
            ans[i][R - 1] = x;
        }
    }
}

vector<vector<int>> create_map(int N, int M, vector<int> A, vector<int> B) {
    vector<vector<int>> ans(2 * N, vector<int>(2 * N, 0));

    init(N);

    for (int i = 0; i < M; i++) {
        v[A[i]].push_back(B[i]);
        v[B[i]].push_back(A[i]);
    }

    dfs(1, 0);

    {
        int cur = 1;
        while (true) {
            isLeft[cur] = true;
            if (child[cur].empty()) {
                break;
            }

            cur = child[cur][0];
        }
    }
    
    // for (int i = 1; i <= N; i++) {
    //     cout << isLeft[i];
    // }
    // cout << endl;

    // for (int i = 1; i <= N; i++) {
    //     for (auto it : child[i]) {
    //         cout << it << " ";
    //     }
    //     cout << endl;
    // }

    computeSizes(N);
    assert(h[1] <= 2 * N && w[1] <= 2 * N);

    // for (int i = 1; i <= N; i++) {
    //     cout << w[i] << " " << h[i] << endl;
    // }

    for (int i = 0; i < 2 * N; i++) {
        for (int j = 0; j < 2 * N; j++) {
            if (i >= h[1] || j >= w[1]) {
                ans[i][j] = 1;
            }
        }
    }
    construct_map(N, ans, 1, h[1] - 1, 0, w[1] - 1);

    return ans;
}