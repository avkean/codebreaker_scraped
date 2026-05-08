#include <bits/stdc++.h>
using namespace std;

struct TestCase {
    int N;
    int Q;
    vector<long long> A;
    vector<int> X;
};

static bool is_power_two(long long x) {
    return x > 0 && (x & (x - 1)) == 0;
}

static bool parse_single(const vector<long long>& tok, vector<TestCase>& out) {
    if (tok.size() < 2) return false;
    size_t p = 0;
    long long nll = tok[p++];
    long long qll = tok[p++];
    if (!is_power_two(nll) || qll < 0) return false;
    int N = (int)nll;
    int Q = (int)qll;
    if (p + (size_t)N + (size_t)Q != tok.size()) return false;

    TestCase tc;
    tc.N = N;
    tc.Q = Q;
    tc.A.resize(N);
    tc.X.resize(Q);
    for (int i = 0; i < N; ++i) tc.A[i] = tok[p++];
    for (int i = 0; i < Q; ++i) {
        long long x = tok[p++];
        if (x < 0 || x >= N) return false;
        tc.X[i] = (int)x;
    }
    out.push_back(move(tc));
    return true;
}

static bool parse_multi(const vector<long long>& tok, vector<TestCase>& out) {
    if (tok.empty()) return false;
    size_t p = 0;
    long long tll = tok[p++];
    if (tll <= 0) return false;
    int T = (int)tll;
    out.clear();
    out.reserve(T);

    for (int tcid = 0; tcid < T; ++tcid) {
        if (p + 2 > tok.size()) return false;
        long long nll = tok[p++];
        long long qll = tok[p++];
        if (!is_power_two(nll) || qll < 0) return false;
        int N = (int)nll;
        int Q = (int)qll;
        if (p + (size_t)N + (size_t)Q > tok.size()) return false;

        TestCase tc;
        tc.N = N;
        tc.Q = Q;
        tc.A.resize(N);
        tc.X.resize(Q);
        for (int i = 0; i < N; ++i) tc.A[i] = tok[p++];
        for (int i = 0; i < Q; ++i) {
            long long x = tok[p++];
            if (x < 0 || x >= N) return false;
            tc.X[i] = (int)x;
        }
        out.push_back(move(tc));
    }

    return p == tok.size();
}

static void solve_one(const TestCase& tc) {
    int N = tc.N;
    int k = 0;
    while ((1 << k) < N) ++k;

    vector<long long> a = tc.A;
    vector<long long> tmp(N);
    vector<long long> inv0(k, 0), inv1(k, 0);

    function<void(int,int,int)> rec = [&](int l, int r, int bit) {
        if (r - l <= 1) return;
        int m = (l + r) >> 1;
        rec(l, m, bit - 1);
        rec(m, r, bit - 1);

        long long greater_cnt = 0;
        long long less_cnt = 0;
        int p_lt = m;
        int p_le = m;
        for (int i = l; i < m; ++i) {
            while (p_lt < r && a[p_lt] < a[i]) ++p_lt;
            greater_cnt += (p_lt - m);
            while (p_le < r && a[p_le] <= a[i]) ++p_le;
            less_cnt += (r - p_le);
        }

        inv0[bit] += greater_cnt;
        inv1[bit] += less_cnt;

        int i = l, j = m, w = l;
        while (i < m && j < r) {
            if (a[i] <= a[j]) tmp[w++] = a[i++];
            else tmp[w++] = a[j++];
        }
        while (i < m) tmp[w++] = a[i++];
        while (j < r) tmp[w++] = a[j++];
        for (int p = l; p < r; ++p) a[p] = tmp[p];
    };

    rec(0, N, k - 1);

    long long ans = 0;
    for (int b = 0; b < k; ++b) ans += inv0[b];

    int mask = 0;
    for (int x : tc.X) {
        for (int b = 0; b < k; ++b) {
            if ((x >> b) & 1) {
                if ((mask >> b) & 1) ans += inv0[b] - inv1[b];
                else ans += inv1[b] - inv0[b];
            }
        }
        mask ^= x;
        cout << ans << "\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<long long> tok;
    long long v;
    while (cin >> v) tok.push_back(v);
    if (tok.empty()) return 0;

    vector<TestCase> tests;
    if (!parse_multi(tok, tests)) {
        tests.clear();
        if (!parse_single(tok, tests)) return 0;
    }

    for (const auto& tc : tests) solve_one(tc);
    return 0;
}
