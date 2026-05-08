
#include <bits/stdc++.h>
using namespace std;
#include "askonegetonefree.h"
Answer guess(int N) {
    auto bin_search = [&](int x) {
        if (x == 1) return 0;
        return __lg(x - 1) + 1;
    };
    const int inf = INT_MAX;
    vector<int> dp(N + 1, inf);
    dp[0] = 0;
    dp[1] = 0;
    vector<int> trace(N + 1, -1);
    for (int i = 2; i <= N; i++) {
        for (int j = 1; j < i; j++) {
            int cost = max({dp[j], dp[i - j], bin_search(j) + bin_search(i - j)}) + 1;
            if (dp[i] > cost) {
                dp[i] = cost;
                trace[i] = j;
            }
        }
    }
    int lx = 0, rx = N - 1;
    int ly = 0, ry = N - 1;
    while (lx != rx || ly != ry) {
        if (lx == ly && rx == ry) {
            int ask = trace[ry - ly + 1];
            int point = ly + ask;
            Answer ret = query(point);
            if (ret.p) {
                lx = point;
            } else {
                rx = point - 1;
            }
            if (ret.q) {
                ly = point;
            } else {
                ry = point - 1;
            }
        } else {
            while (lx < rx) {
                int mid = lx + rx + 1 >> 1;
                Answer ret = query(mid);
                if (ret.p) {
                    lx = mid;
                } else {
                    rx = mid - 1;
                }
            }
            while (ly < ry) {
                int mid = ly + ry + 1 >> 1;
                Answer ret = query(mid);
                if (ret.q) {
                    ly = mid;
                } else {
                    ry = mid - 1;
                }
            }
        }
    }
    return Answer{lx, ly};
}
