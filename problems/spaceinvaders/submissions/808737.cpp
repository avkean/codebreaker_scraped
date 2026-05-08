#include <bits/stdc++.h>
using namespace std;

static inline vector<int> sliding_max_1d(const vector<int>& a, int k) {
    int n = (int)a.size();
    vector<int> res;
    if (k > n) return res;
    res.reserve(n - k + 1);

    deque<int> dq;
    for (int i = 0; i < n; i++) {
        while (!dq.empty() && a[dq.back()] <= a[i]) dq.pop_back();
        dq.push_back(i);
        if (dq.front() <= i - k) dq.pop_front();
        if (i >= k - 1) res.push_back(a[dq.front()]);
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int R, C;
    cin >> R >> C;
    int N = R * C;

    vector<vector<int>> T(R, vector<int>(C, 0));
    for (int i = 1; i <= N; i++) {
        int a, b;
        cin >> a >> b;
        --a; --b;
        T[a][b] = i;
    }

    int K = min(R, C);
    vector<int> bestAtTime(N + 1, 0);

    for (int k = 1; k <= K; k++) {
        int outC = C - k + 1;

        vector<vector<int>> rowMax(R, vector<int>(outC));
        for (int r = 0; r < R; r++) {
            vector<int> mx = sliding_max_1d(T[r], k);
            for (int j = 0; j < outC; j++) rowMax[r][j] = mx[j];
        }

        for (int j = 0; j < outC; j++) {
            deque<int> dq;
            for (int r = 0; r < R; r++) {
                while (!dq.empty() && rowMax[dq.back()][j] <= rowMax[r][j]) dq.pop_back();
                dq.push_back(r);
                if (dq.front() <= r - k) dq.pop_front();
                if (r >= k - 1) {
                    int t = rowMax[dq.front()][j];
                    int area = k * k;
                    if (bestAtTime[t] < area) bestAtTime[t] = area;
                }
            }
        }
    }

    for (int i = 1; i <= N; i++) {
        bestAtTime[i] = max(bestAtTime[i], bestAtTime[i - 1]);
    }

    for (int i = 1; i <= N; i++) {
        cout << bestAtTime[i] << "\n";
    }
    return 0;
}
