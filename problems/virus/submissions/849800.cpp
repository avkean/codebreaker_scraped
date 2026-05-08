#include <bits/stdc++.h>
using namespace std;
using ll = long long;

static const ll INF = (1LL << 60);

struct ColDS {
    const vector<ll>* cols = nullptr;
    int cnt[305];
    set<int> active;
    multiset<ll> gaps;

    void init(const vector<ll>& c) { cols = &c; clear(); }
    void clear() {
        memset(cnt, 0, sizeof(cnt));
        active.clear();
        gaps.clear();
    }

    inline void eraseGap(ll x) {
        auto it = gaps.find(x);
        if (it != gaps.end()) gaps.erase(it);
    }

    void addCol(int idx) {
        if (++cnt[idx] > 1) return;

        auto itR = active.lower_bound(idx);
        bool hasR = (itR != active.end());
        bool hasL = (itR != active.begin());

        int L = -1, R = -1;
        if (hasR) R = *itR;
        if (hasL) L = *prev(itR);

        const auto &arr = *cols;
        if (hasL && hasR) eraseGap(arr[R] - arr[L] - 1);
        if (hasL) gaps.insert(arr[idx] - arr[L] - 1);
        if (hasR) gaps.insert(arr[R] - arr[idx] - 1);

        active.insert(idx);
    }

    inline void stats(ll C, ll &A, ll &B, ll &G) {
        const auto &arr = *cols;
        int li = *active.begin();
        int ri = *active.rbegin();
        A = arr[li] - 1;
        B = C - arr[ri];
        G = gaps.empty() ? 0 : *gaps.rbegin();
    }
};

struct Seed {
    ll row;
    int cidx;
};

static ll preA[305][305], preB[305][305], preG[305][305];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll R, C;
    cin >> R >> C;
    int N;
    cin >> N;

    vector<pair<ll,ll>> inp(N);
    vector<ll> uniqCols;
    uniqCols.reserve(N);

    ll minRow = R, maxRow = 1;
    ll minCol = C, maxCol = 1;

    for (int i = 0; i < N; ++i) {
        ll s, e;
        cin >> s >> e;
        inp[i] = {s, e};
        uniqCols.push_back(e);
        minRow = min(minRow, s);
        maxRow = max(maxRow, s);
        minCol = min(minCol, e);
        maxCol = max(maxCol, e);
    }

    sort(uniqCols.begin(), uniqCols.end());
    uniqCols.erase(unique(uniqCols.begin(), uniqCols.end()), uniqCols.end());

    vector<Seed> seeds;
    seeds.reserve(N);
    for (auto &p : inp) {
        int ci = int(lower_bound(uniqCols.begin(), uniqCols.end(), p.second) - uniqCols.begin());
        seeds.push_back({p.first, ci});
    }
    sort(seeds.begin(), seeds.end(), [](const Seed& a, const Seed& b) {
        if (a.row != b.row) return a.row < b.row;
        return a.cidx < b.cidx;
    });

    ll rows[305];
    int cidx[305];
    for (int i = 0; i < N; ++i) {
        rows[i] = seeds[i].row;
        cidx[i] = seeds[i].cidx;
    }

    ColDS ds;
    ds.init(uniqCols);
    for (int l = 0; l < N; ++l) {
        ds.clear();
        for (int r = l; r < N; ++r) {
            ds.addCol(cidx[r]);
            ll A, B, G;
            ds.stats(C, A, B, G);
            preA[l][r] = A;
            preB[l][r] = B;
            preG[l][r] = G;
        }
    }

    vector<ll> uniqRows;
    uniqRows.reserve(N);
    for (auto &p : inp) uniqRows.push_back(p.first);
    sort(uniqRows.begin(), uniqRows.end());
    uniqRows.erase(unique(uniqRows.begin(), uniqRows.end()), uniqRows.end());

    ll maxInnerGap = 0;
    for (int i = 0; i + 1 < (int)uniqRows.size(); ++i) {
        maxInnerGap = max(maxInnerGap, uniqRows[i + 1] - uniqRows[i] - 1);
    }
    ll vCover = max((minRow - 1) + (R - maxRow), maxInnerGap);

    vector<ll> candV;
    candV.reserve(350000);

    auto pushV = [&](ll v) {
        if (vCover <= v && v <= 2 * (R - 1)) candV.push_back(v);
    };

    pushV(vCover);
    pushV(0);
    pushV(R - 1);
    pushV(2 * (R - 1));

    for (ll x : uniqRows) {
        ll a1 = x - 1;
        ll a2 = R - x;
        ll a3 = (R - 1) + (x - 1);
        ll a4 = (R - 1) + (R - x);
        for (ll e : {a1, a2, a3, a4}) {
            pushV(e - 1);
            pushV(e);
            pushV(e + 1);
        }
    }

    int M = (int)uniqRows.size();
    for (int i = 0; i < M; ++i) {
        for (int j = i; j < M; ++j) {
            ll d = llabs(uniqRows[j] - uniqRows[i]);
            pushV(d - 1);
            pushV(d);
            pushV(d + 1);
            pushV((R - 1) - d);
            pushV((R - 1) + d);
            pushV(2 * (R - 1) - d);
        }
    }

    sort(candV.begin(), candV.end());
    candV.erase(unique(candV.begin(), candV.end()), candV.end());

    ll ans = R + C - 2;
    ll H0 = (minCol - 1) + (C - maxCol);

    ll segS[705], segE[705], valA[705], valB[705], valG[705];
    ll startDirect[705], startShift[705], candL[1505];
    int dqA[705], dqB[705], dqG[705];

    for (ll v : candV) {
        if (v + H0 >= ans) break;

        ll lo = max(0LL, v - (R - 1));
        ll hi = min(v, R - 1);

        ll ZL = 1 + lo;
        ll ZR = R + hi;

        int l = int(lower_bound(rows, rows + N, ZL - v) - rows);
        int r = int(upper_bound(rows, rows + N, ZL) - rows) - 1;

        int mseg = 0;
        ll cur = ZL;

        while (cur <= ZR) {
            ll nxt = ZR + 1;
            if (r + 1 < N && rows[r + 1] < nxt) nxt = rows[r + 1];
            if (l < N) {
                ll outT = rows[l] + v + 1;
                if (outT < nxt) nxt = outT;
            }

            if (nxt > cur) {
                segS[mseg] = cur;
                segE[mseg] = nxt - 1;
                if (l <= r) {
                    valA[mseg] = preA[l][r];
                    valB[mseg] = preB[l][r];
                    valG[mseg] = preG[l][r];
                } else {
                    valA[mseg] = valB[mseg] = valG[mseg] = INF / 4;
                }
                ++mseg;
                cur = nxt;
            }

            if (cur > ZR) break;
            while (l < N && rows[l] + v + 1 == cur) ++l;
            while (r + 1 < N && rows[r + 1] == cur) ++r;
        }

        ll Llo = 1 + lo;
        ll Lhi = 1 + hi;

        int n1 = 0, n2 = 0;
        for (int i = 0; i < mseg; ++i) {
            ll p = segS[i];
            if (Llo <= p && p <= Lhi) startDirect[n1++] = p;
            ll q = p - R + 1;
            if (Llo <= q && q <= Lhi) startShift[n2++] = q;
        }

        int nc = 0;
        ll last = LLONG_MIN;
        auto emit = [&](ll x) {
            if (x != last) {
                candL[nc++] = x;
                last = x;
            }
        };

        emit(Llo);
        int i1 = 0, i2 = 0;
        while (i1 < n1 || i2 < n2) {
            ll x;
            if (i2 == n2 || (i1 < n1 && startDirect[i1] <= startShift[i2])) x = startDirect[i1++];
            else x = startShift[i2++];
            emit(x);
        }
        emit(Lhi);

        int hA = 0, tA = 0;
        int hB = 0, tB = 0;
        int hG = 0, tG = 0;
        int left = 0, right = -1;

        ll bestH = INF;

        auto pushIdx = [&](int idx) {
            while (tA > hA && valA[dqA[tA - 1]] <= valA[idx]) --tA;
            dqA[tA++] = idx;

            while (tB > hB && valB[dqB[tB - 1]] <= valB[idx]) --tB;
            dqB[tB++] = idx;

            while (tG > hG && valG[dqG[tG - 1]] <= valG[idx]) --tG;
            dqG[tG++] = idx;
        };

        for (int ci = 0; ci < nc; ++ci) {
            ll L = candL[ci];
            ll RR = L + R - 1;

            while (left < mseg && segE[left] < L) {
                if (hA < tA && dqA[hA] == left) ++hA;
                if (hB < tB && dqB[hB] == left) ++hB;
                if (hG < tG && dqG[hG] == left) ++hG;
                ++left;
            }

            while (right + 1 < mseg && segS[right + 1] <= RR) {
                ++right;
                pushIdx(right);
            }

            if (left <= right) {
                ll A = valA[dqA[hA]];
                ll B = valB[dqB[hB]];
                ll G = valG[dqG[hG]];
                ll h = max(A + B, G);
                if (h < bestH) bestH = h;
            }
        }

        ll total = v + bestH;
        if (total < ans) ans = total;
    }

    cout << ans << '\n';
    return 0;
}