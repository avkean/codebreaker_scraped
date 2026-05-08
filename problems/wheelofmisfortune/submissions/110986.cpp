#include <bits/stdc++.h>

using namespace std;

const int mod = 1e9 + 7;
int magic_1[][8] = {
    {1, 0, 2, -1},
    {2, 1, 0, 3, -1},
    {4, 1, 0, 3, 2, 5, -1},
    {5, 2, 4, 1, 0, 3, 6, -1}
};
int magic_2[][8] = {
    {2, 0, 1, -1},
    {4, 1, 2, 0, 3, -1},
    {5, 2, 0, 3, 1, 4, -1}
};
int magic_3[][8] = {
    {3, 0, 1, 2, -1},
    {5, 2, 3, 0, 1, 4, -1},
    {6, 3, 0, 1, 4, 2, 5, -1},
    {3, 0, 2, 1, 4, -1},
    {4, 1, 3, 0, 2, 5, -1}
};

vector <int> data(int id, int num, int offset = 0, int rev = 0) {
    int *a;
    if (id == 1) a = magic_1[num];
    else if (id == 2) a = magic_2[num];
    else a = magic_3[num];
    vector <int> v;
    for (int i = 0; a[i] >= 0; ++i) v.push_back(a[i] + offset);
    if (rev) reverse(v.begin(), v.end());
    return v;
}

int N, M, p;
bool adj[1000006][10];

bool check(vector <int> v, int round = 0, int fragmented = -1) {
    if (round) v.push_back(v[0]);
    for (int i = 0; i + 1 < v.size(); ++i) if (adj[v[i]][v[i+1] - v[i] + 3] && i != fragmented) return 0;
    return 1;
}

bool used[15];
vector <int> v;
void backtrack(int expected_size, int last, int expected_last, long long &add, int round = 0) {
    if (v.size() == expected_size) {
        if (last == expected_last && check(v, round)) ++add;
        return;
    }
    int L = max(N - expected_size, last - p), R = min(N - 1, last + p);
    for (int i = L; i <= R; ++i) if (!used[N-i]) {
        v.push_back(i);
        used[N-i] = 1;
        backtrack(expected_size, i, expected_last, add, round);
        v.pop_back();
        used[N-i] = 0;
    }
}

long long solve(void) {
    if (N == 1) return 1;
    if (p == 0) return 0;
    if (p == 1) return N == 2 && M == 0;
    if (p == 2) {
        int ret = 0, i;
        vector <int> c;
        for (i = 0; i < N; i += 2) c.push_back(i);
        if (i == N - 1) --i; else ++i;
        for (; i > 0; i -= 2) c.push_back(i);
        ret += check(c, 1);
        reverse(c.begin() + 1, c.end());
        ret += check(c, 1);
        return ret;
    }

    if (N <= 7) {
        long long ret = 0;
        for (int i = 1; i <= p; ++i) {
            v.clear(); v.push_back(0); memset(used, 0, sizeof used); used[N] = 1;
            backtrack(N, 0, i, ret, 1);
        }
        return ret;
    }

    vector <long long> f(N, 0), g(N, 0);
    for (int i = N - 2; i >= max(0, N - 7); --i) {
        v.clear(); v.push_back(i); memset(used, 0, sizeof used); used[N-i] = 1;
        backtrack(N - i, i, i + 1, f[i]);
        v.clear(); v.push_back(i + 1); memset(used, 0, sizeof used); used[N-i-1] = 1;
        backtrack(N - i, i + 1, i, g[i]);
    }
    vector <int> vf[4], vg[4];
    for (int i = 0; i < 4; ++i) vf[i] = data(1, i, N - 8, 0), vg[i] = data(1, i, N - 8, 1);
    for (int i = N - 8; i >= 1; --i) {
        f[i] = (g[i+1] * check(vf[0], 0, 0) + g[i+2] * check(vf[1], 0, 1) + g[i+4] * check(vf[2], 0, 1) + g[i+5] * check(vf[3], 0, 3)) % mod;
        g[i] = (f[i+1] * check(vg[0], 0, 1) + f[i+2] * check(vg[1], 0, 1) + f[i+4] * check(vg[2], 0, 3) + f[i+5] * check(vg[3], 0, 2)) % mod;
        for (int j = 0; j < 4; ++j) for (int k = 0; k < vf[j].size(); ++k) --vf[j][k], --vg[j][k];
    }
    f[0] = (g[1] * check(vf[0]) + g[2] * check(vf[1]) + g[4] * check(vf[2]) + g[5] * check(vf[3])) % mod;
    g[0] = (f[1] * check(vg[0]) + f[2] * check(vg[1]) + f[4] * check(vg[2]) + f[5] * check(vg[3])) % mod;
    long long ret = (f[0]
                  + f[1] * check(data(2, 0)) + f[3] * check(data(2, 1)) + f[4] * check(data(2, 2))
                  + f[2] * check(data(3, 0)) + f[4] * check(data(3, 1)) + f[5] * check(data(3, 2)) + g[3] * check(data(3, 3)) + g[4] * check(data(3, 4))) % mod;
    return ret;
}

int main(void) {
    cin >> N >> M >> p;
    for (int i = 0; i < M; ++i) {
        int u, v;
        cin >> u >> v;
        if (abs(u - v) <= 3) adj[N - u][u - v + 3] = 1;
    }
    long long ans = solve();
    cerr << ans << endl;
    cout << ans << endl;
}