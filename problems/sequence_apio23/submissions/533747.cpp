#include "sequence_apio23.h"

#include <bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<int, int> pii;
const int N = 5e5 + 5;
int cnt[N];
struct Segtree
{
    int tremx[N << 2], tag[N << 2], n;
    inline void build(int nn) { n = nn; }
    inline void pushdown(int p, int l, int r)
    {
        if (tag[p] == 0)
            return;
        tremx[p << 1] += tag[p];
        tag[p << 1] += tag[p];
        tremx[p << 1 | 1] += tag[p];
        tag[p << 1 | 1] += tag[p];
        tag[p] = 0;
    }
    inline void pushup(int p)
    {
        tremx[p] = max(tremx[p << 1], tremx[p << 1 | 1]);
    }
    void _upd(int p, int uL, int uR, int l, int r, int val)
    { // [l, r] +val
        if (uL <= l && r <= uR)
        {
            tremx[p] += val;
            tag[p] += val;
            return;
        }
        pushdown(p, l, r);
        int mid = (l + r) >> 1;
        if (uL <= mid)
            _upd(p << 1, uL, uR, l, mid, val);
        if (mid < uR)
            _upd(p << 1 | 1, uL, uR, mid + 1, r, val);
        pushup(p);
    }
    int _queryMax(int p, int qL, int qR, int l, int r)
    {
        if (qL <= l && r <= qR)
            return tremx[p];
        pushdown(p, l, r);
        int mid = (l + r) >> 1, ret = INT_MIN;
        if (qL <= mid)
            ret = max(ret, _queryMax(p << 1, qL, qR, l, mid));
        if (mid < qR)
            ret = max(ret, _queryMax(p << 1 | 1, qL, qR, mid + 1, r));
        pushup(p);
        return ret;
    }
    void upd(int uL, int val) { _upd(1, uL, n, 1, n, val); }
    int queryMax(int qL, int qR) { return _queryMax(1, qL, qR, 1, n); }
} T1, T2;
vector<int> vec[N], Max1, Max2;
struct BITcmax
{
    int tre[N << 1], n;
    inline void clear(int n)
    {
        memset(tre, 0, (n + 1) << 2);
    }
    inline void init(int nn) { n = nn; }
    void upd(int pos, int val)
    {
        for (; pos <= n; pos += (pos & (-pos)))
            tre[pos] = max(tre[pos], val);
    }
    int query(int pos)
    {
        int ret = 0;
        for (; pos; pos &= (pos - 1))
            ret = max(ret, tre[pos]);
        return ret;
    }
} T3;
vector<pair<pii, int>> Point, Query;
vector<int> B;
int sequence(int N, std::vector<int> A)
{
    T1.build(N), T2.build(N);
    for (int i = 0; i < N; i++)
        vec[A[i]].push_back(i + 1), T1.upd(i + 1, 1), T2.upd(i + 1, -1);
    int Ans = 1;
    for (int i = 1; i <= N; i++)
    {
        for (auto v : vec[i - 1])
            T1.upd(v, -2);
        for (auto v : vec[i])
            T2.upd(v, 2);
        if (vec[i].empty())
            continue;
        Max1.clear();
        Max2.clear();
        if (vec[i][0] > 1)
            Max1.push_back(max(0, T1.queryMax(1, vec[i][0] - 1))), Max2.push_back(max(0, T2.queryMax(1, vec[i][0] - 1)));
        else
            Max1.push_back(0), Max2.push_back(0);
        for (int j = 0; j < vec[i].size(); j++)
        {
            int v = vec[i][j];
            if (j + 1 == vec[i].size())
                Max1.push_back(T1.queryMax(v, N)), Max2.push_back(T2.queryMax(v, N));
            else
                Max1.push_back(T1.queryMax(v, vec[i][j + 1] - 1)), Max2.push_back(T2.queryMax(v, vec[i][j + 1] - 1));
        }
        B.clear();
        for (int j = 0; j < Max1.size(); j++)
        {
            if (j)
                Point.emplace_back(pii(Max1[j], Max2[j]), j), B.push_back(Max2[j]);
            Query.emplace_back(pii((j << 1) - Max2[j], (j << 1) - Max1[j]), j), B.push_back((j << 1) - Max1[j]);
        }
        sort(B.begin(), B.end());
        B.erase(unique(B.begin(), B.end()), B.end());
        for (auto &v : Point)
            v.first.second = lower_bound(B.begin(), B.end(), v.first.second) - B.begin() + 1;
        for (auto &v : Query)
            v.first.second = lower_bound(B.begin(), B.end(), v.first.second) - B.begin() + 1;
        sort(Point.begin(), Point.end());
        reverse(Point.begin(), Point.end());
        sort(Query.begin(), Query.end());
        reverse(Query.begin(), Query.end());
        T3.init(B.size());
        int ppos = 0;
        for (auto v : Query)
        {
            while (ppos < Point.size() && v.first.first <= Point[ppos].first.first)
                T3.upd(B.size() - Point[ppos].first.second + 1, Point[ppos].second), ppos++;
            Ans = max(Ans, T3.query(B.size() - v.first.second + 1) - v.second);
        }
        T3.clear(B.size());
        Point.clear();
        Query.clear();
    }
    return Ans;
}
