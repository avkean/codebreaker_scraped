#include <bits/stdc++.h>
using namespace std;

using int64 = long long;
using u64 = unsigned long long;
using i128 = __int128_t;

static const int64 INF64 = (int64)4e18;

struct FastScanner {
    static constexpr int BUFSIZE = 1 << 20;
    int idx = 0, size = 0;
    char buf[BUFSIZE];

    inline char getChar() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size == 0) return 0;
        }
        return buf[idx++];
    }

    template <class T>
    bool readInt(T &out) {
        char c;
        do {
            c = getChar();
            if (!c) return false;
        } while (c != '-' && (c < '0' || c > '9'));

        T sign = 1;
        if (c == '-') {
            sign = -1;
            c = getChar();
        }

        T val = 0;
        while (c >= '0' && c <= '9') {
            val = val * 10 + (c - '0');
            c = getChar();
        }
        out = val * sign;
        return true;
    }
};

template <class Key, class Val>
struct RadixHeap {
    static_assert(is_unsigned<Key>::value, "Key must be unsigned");

    array<vector<pair<Key, Val>>, 65> buckets;
    Key last = 0;
    size_t sz = 0;

    static int bsr(Key x) {
        return x ? 64 - __builtin_clzll(x) : 0;
    }

    bool empty() const { return sz == 0; }

    void push(Key key, Val val) {
        buckets[bsr(key ^ last)].push_back({key, val});
        ++sz;
    }

    pair<Key, Val> pop() {
        if (buckets[0].empty()) {
            int i = 1;
            while (buckets[i].empty()) ++i;
            Key new_last = buckets[i][0].first;
            for (auto &p : buckets[i]) new_last = min(new_last, p.first);
            last = new_last;
            for (auto &p : buckets[i]) {
                buckets[bsr(p.first ^ last)].push_back(p);
            }
            buckets[i].clear();
        }
        auto res = buckets[0].back();
        buckets[0].pop_back();
        --sz;
        return res;
    }
};

struct Interval {
    int64 L, R;
    int li, ri;
};

struct Solver {
    int n, t, q;
    vector<array<int64, 4>> rects;

    int64 leftBound, rightBound, bottomBound, topBound;

    vector<int64> xStarts, yStarts;
    vector<Interval> xInts, yInts;
    vector<int64> cornerX, cornerY;
    vector<int> xBelong, yBelong;

    int XN, YN;
    int K, L;

    vector<unsigned char> blocked;
    vector<unsigned char> hPassable;
    vector<unsigned char> vPassable;
    vector<int64> distNode;

    vector<int64> leftLoDist, leftHiDist, rightLoDist, rightHiDist;
    vector<int64> topLoDist, topHiDist, bottomLoDist, bottomHiDist;
    int64 bestTL = INF64, bestTR = INF64, bestBL = INF64, bestBR = INF64;

    inline int cellId(int xi, int yi) const { return xi * L + yi; }
    inline int nodeId(int xi, int yi) const { return xi * YN + yi; }
    inline int hEdgeId(int xi, int yi) const { return xi * YN + yi; }
    inline int vEdgeId(int xi, int yi) const { return xi * (YN - 1) + yi; }

    static inline int64 floorHalf(int64 x) {
        return x / 2;
    }

    static inline void appendInt64(string &out, int64 x) {
        if (x == 0) {
            out += "0\n";
            return;
        }
        if (x < 0) {
            out.push_back('-');
            x = -x;
        }
        char buf[32];
        int len = 0;
        while (x > 0) {
            buf[len++] = char('0' + (x % 10));
            x /= 10;
        }
        while (len--) out.push_back(buf[len]);
        out.push_back('\n');
    }

    inline int intervalIndex(const vector<int64>& starts, int64 x) const {
        return int(upper_bound(starts.begin(), starts.end(), x) - starts.begin()) - 1;
    }

    static inline int firstGE(const int64 *a, int n, int64 x) {
        return int(lower_bound(a, a + n, x) - a);
    }

    static inline int firstGT(const int64 *a, int n, int from, int64 x) {
        return int(upper_bound(a + from, a + n, x) - a);
    }

    void readInput(FastScanner &fs) {
        fs.readInt(n);
        fs.readInt(t);
        fs.readInt(q);
        rects.resize(n);
        for (int i = 0; i < n; ++i) {
            fs.readInt(rects[i][0]);
            fs.readInt(rects[i][1]);
            fs.readInt(rects[i][2]);
            fs.readInt(rects[i][3]);
        }
    }

    void buildIntervals() {
        int64 minA = 0, maxB = 0, minC = 0, maxD = 0;
        for (auto &r : rects) {
            minA = min(minA, r[0]);
            maxB = max(maxB, r[1]);
            minC = min(minC, r[2]);
            maxD = max(maxD, r[3]);
        }
        leftBound = minA - 1;
        rightBound = maxB + 1;
        bottomBound = minC - 1;
        topBound = maxD + 1;

        xStarts = {leftBound, 0, 1, rightBound + 1};
        yStarts = {bottomBound, 0, 1, topBound + 1};
        xStarts.reserve(2 * n + 4);
        yStarts.reserve(2 * n + 4);
        for (auto &r : rects) {
            xStarts.push_back(r[0]);
            xStarts.push_back(r[1] + 1);
            yStarts.push_back(r[2]);
            yStarts.push_back(r[3] + 1);
        }
        sort(xStarts.begin(), xStarts.end());
        xStarts.erase(unique(xStarts.begin(), xStarts.end()), xStarts.end());
        sort(yStarts.begin(), yStarts.end());
        yStarts.erase(unique(yStarts.begin(), yStarts.end()), yStarts.end());

        for (int i = 0; i + 1 < (int)xStarts.size(); ++i) {
            int64 l = xStarts[i], r = xStarts[i + 1] - 1;
            if (l <= r) xInts.push_back({l, r, -1, -1});
        }
        for (int i = 0; i + 1 < (int)yStarts.size(); ++i) {
            int64 l = yStarts[i], r = yStarts[i + 1] - 1;
            if (l <= r) yInts.push_back({l, r, -1, -1});
        }
        K = (int)xInts.size();
        L = (int)yInts.size();

        cornerX.reserve(2 * K);
        cornerY.reserve(2 * L);
        for (auto &it : xInts) {
            cornerX.push_back(it.L);
            cornerX.push_back(it.R);
        }
        for (auto &it : yInts) {
            cornerY.push_back(it.L);
            cornerY.push_back(it.R);
        }
        sort(cornerX.begin(), cornerX.end());
        cornerX.erase(unique(cornerX.begin(), cornerX.end()), cornerX.end());
        sort(cornerY.begin(), cornerY.end());
        cornerY.erase(unique(cornerY.begin(), cornerY.end()), cornerY.end());
        XN = (int)cornerX.size();
        YN = (int)cornerY.size();

        for (auto &it : xInts) {
            it.li = lower_bound(cornerX.begin(), cornerX.end(), it.L) - cornerX.begin();
            it.ri = lower_bound(cornerX.begin(), cornerX.end(), it.R) - cornerX.begin();
        }
        for (auto &it : yInts) {
            it.li = lower_bound(cornerY.begin(), cornerY.end(), it.L) - cornerY.begin();
            it.ri = lower_bound(cornerY.begin(), cornerY.end(), it.R) - cornerY.begin();
        }

        xBelong.assign(XN, -1);
        yBelong.assign(YN, -1);
        for (int i = 0; i < K; ++i) {
            xBelong[xInts[i].li] = i;
            xBelong[xInts[i].ri] = i;
        }
        for (int j = 0; j < L; ++j) {
            yBelong[yInts[j].li] = j;
            yBelong[yInts[j].ri] = j;
        }
    }

    void buildBlocked() {
        vector<int> xa(n), xb(n), ya(n), yb(n);
        for (int i = 0; i < n; ++i) {
            auto &r = rects[i];
            xa[i] = lower_bound(xStarts.begin(), xStarts.end(), r[0]) - xStarts.begin();
            xb[i] = lower_bound(xStarts.begin(), xStarts.end(), r[1] + 1) - xStarts.begin() - 1;
            ya[i] = lower_bound(yStarts.begin(), yStarts.end(), r[2]) - yStarts.begin();
            yb[i] = lower_bound(yStarts.begin(), yStarts.end(), r[3] + 1) - yStarts.begin() - 1;
        }

        vector<int> diff((K + 1) * (L + 1), 0);
        auto did = [&](int i, int j) { return i * (L + 1) + j; };
        for (int i = 0; i < n; ++i) {
            int x1 = xa[i], x2 = xb[i], y1 = ya[i], y2 = yb[i];
            diff[did(x1, y1)]++;
            diff[did(x2 + 1, y1)]--;
            diff[did(x1, y2 + 1)]--;
            diff[did(x2 + 1, y2 + 1)]++;
        }
        for (int i = 0; i <= K; ++i) {
            for (int j = 1; j <= L; ++j) diff[did(i, j)] += diff[did(i, j - 1)];
        }
        for (int j = 0; j <= L; ++j) {
            for (int i = 1; i <= K; ++i) diff[did(i, j)] += diff[did(i - 1, j)];
        }

        blocked.assign(K * L, 0);
        for (int i = 0; i < K; ++i) {
            for (int j = 0; j < L; ++j) blocked[cellId(i, j)] = (diff[did(i, j)] > 0);
        }
    }

    void buildPassableEdges() {
        hPassable.assign((XN - 1) * YN, 0);
        vPassable.assign(XN * (YN - 1), 0);

        for (int yi = 0; yi < YN; ++yi) {
            int yCell = yBelong[yi];
            for (int xi = 0; xi + 1 < XN; ++xi) {
                int xCell1 = xBelong[xi];
                int xCell2 = xBelong[xi + 1];
                bool ok = !blocked[cellId(xCell1, yCell)];
                if (ok && xCell2 != xCell1) ok = !blocked[cellId(xCell2, yCell)];
                hPassable[hEdgeId(xi, yi)] = (unsigned char)ok;
            }
        }
        for (int xi = 0; xi < XN; ++xi) {
            int xCell = xBelong[xi];
            for (int yi = 0; yi + 1 < YN; ++yi) {
                int yCell1 = yBelong[yi];
                int yCell2 = yBelong[yi + 1];
                bool ok = !blocked[cellId(xCell, yCell1)];
                if (ok && yCell2 != yCell1) ok = !blocked[cellId(xCell, yCell2)];
                vPassable[vEdgeId(xi, yi)] = (unsigned char)ok;
            }
        }
    }

    void runDijkstra() {
        int totalNodes = XN * YN;
        distNode.assign(totalNodes, INF64);
        int sx = lower_bound(cornerX.begin(), cornerX.end(), 0) - cornerX.begin();
        int sy = lower_bound(cornerY.begin(), cornerY.end(), 0) - cornerY.begin();
        int source = nodeId(sx, sy);

        RadixHeap<u64, int> pq;
        distNode[source] = 0;
        pq.push(0, source);

        while (!pq.empty()) {
            auto [ukey, id] = pq.pop();
            int64 cd = (int64)ukey;
            if (cd != distNode[id]) continue;

            int xi = id / YN;
            int yi = id % YN;

            if (xi > 0 && hPassable[hEdgeId(xi - 1, yi)]) {
                int nid = nodeId(xi - 1, yi);
                int64 nd = cd + (cornerX[xi] - cornerX[xi - 1]);
                if (nd < distNode[nid]) {
                    distNode[nid] = nd;
                    pq.push((u64)nd, nid);
                }
            }
            if (xi + 1 < XN && hPassable[hEdgeId(xi, yi)]) {
                int nid = nodeId(xi + 1, yi);
                int64 nd = cd + (cornerX[xi + 1] - cornerX[xi]);
                if (nd < distNode[nid]) {
                    distNode[nid] = nd;
                    pq.push((u64)nd, nid);
                }
            }
            if (yi > 0 && vPassable[vEdgeId(xi, yi - 1)]) {
                int nid = nodeId(xi, yi - 1);
                int64 nd = cd + (cornerY[yi] - cornerY[yi - 1]);
                if (nd < distNode[nid]) {
                    distNode[nid] = nd;
                    pq.push((u64)nd, nid);
                }
            }
            if (yi + 1 < YN && vPassable[vEdgeId(xi, yi)]) {
                int nid = nodeId(xi, yi + 1);
                int64 nd = cd + (cornerY[yi + 1] - cornerY[yi]);
                if (nd < distNode[nid]) {
                    distNode[nid] = nd;
                    pq.push((u64)nd, nid);
                }
            }
        }
    }

    void buildBoundaryData() {
        leftLoDist.resize(L);
        leftHiDist.resize(L);
        rightLoDist.resize(L);
        rightHiDist.resize(L);
        topLoDist.resize(K);
        topHiDist.resize(K);
        bottomLoDist.resize(K);
        bottomHiDist.resize(K);

        int leftXi = xInts[0].li;
        int rightXi = xInts.back().ri;
        int topYi = yInts.back().ri;
        int bottomYi = yInts[0].li;

        for (int j = 0; j < L; ++j) {
            leftLoDist[j] = distNode[nodeId(leftXi, yInts[j].li)];
            leftHiDist[j] = distNode[nodeId(leftXi, yInts[j].ri)];
            rightLoDist[j] = distNode[nodeId(rightXi, yInts[j].li)];
            rightHiDist[j] = distNode[nodeId(rightXi, yInts[j].ri)];

            bestTL = min(bestTL, leftLoDist[j] + (topBound - yInts[j].L));
            bestTL = min(bestTL, leftHiDist[j] + (topBound - yInts[j].R));
            bestBL = min(bestBL, leftLoDist[j] + (yInts[j].L - bottomBound));
            bestBL = min(bestBL, leftHiDist[j] + (yInts[j].R - bottomBound));

            bestTR = min(bestTR, rightLoDist[j] + (topBound - yInts[j].L));
            bestTR = min(bestTR, rightHiDist[j] + (topBound - yInts[j].R));
            bestBR = min(bestBR, rightLoDist[j] + (yInts[j].L - bottomBound));
            bestBR = min(bestBR, rightHiDist[j] + (yInts[j].R - bottomBound));
        }

        for (int i = 0; i < K; ++i) {
            topLoDist[i] = distNode[nodeId(xInts[i].li, topYi)];
            topHiDist[i] = distNode[nodeId(xInts[i].ri, topYi)];
            bottomLoDist[i] = distNode[nodeId(xInts[i].li, bottomYi)];
            bottomHiDist[i] = distNode[nodeId(xInts[i].ri, bottomYi)];

            bestTL = min(bestTL, topLoDist[i] + (xInts[i].L - leftBound));
            bestTL = min(bestTL, topHiDist[i] + (xInts[i].R - leftBound));
            bestTR = min(bestTR, topLoDist[i] + (rightBound - xInts[i].L));
            bestTR = min(bestTR, topHiDist[i] + (rightBound - xInts[i].R));

            bestBL = min(bestBL, bottomLoDist[i] + (xInts[i].L - leftBound));
            bestBL = min(bestBL, bottomHiDist[i] + (xInts[i].R - leftBound));
            bestBR = min(bestBR, bottomLoDist[i] + (rightBound - xInts[i].L));
            bestBR = min(bestBR, bottomHiDist[i] + (rightBound - xInts[i].R));
        }
    }

    void preprocess() {
        buildIntervals();
        buildBlocked();
        buildPassableEdges();
        runDijkstra();
        buildBoundaryData();
    }

    inline int64 leftBoundaryDist(int64 y) const {
        int j = intervalIndex(yStarts, y);
        return min(leftLoDist[j] + (y - yInts[j].L), leftHiDist[j] + (yInts[j].R - y));
    }
    inline int64 rightBoundaryDist(int64 y) const {
        int j = intervalIndex(yStarts, y);
        return min(rightLoDist[j] + (y - yInts[j].L), rightHiDist[j] + (yInts[j].R - y));
    }
    inline int64 topBoundaryDist(int64 x) const {
        int i = intervalIndex(xStarts, x);
        return min(topLoDist[i] + (x - xInts[i].L), topHiDist[i] + (xInts[i].R - x));
    }
    inline int64 bottomBoundaryDist(int64 x) const {
        int i = intervalIndex(xStarts, x);
        return min(bottomLoDist[i] + (x - xInts[i].L), bottomHiDist[i] + (xInts[i].R - x));
    }

    int64 answerType1Point(int64 x, int64 y) const {
        if (x >= leftBound && x <= rightBound && y >= bottomBound && y <= topBound) {
            int i = intervalIndex(xStarts, x);
            int j = intervalIndex(yStarts, y);
            if (blocked[cellId(i, j)]) return -1;
            const Interval &ix = xInts[i];
            const Interval &iy = yInts[j];
            int ids[4] = {
                nodeId(ix.li, iy.li),
                nodeId(ix.li, iy.ri),
                nodeId(ix.ri, iy.li),
                nodeId(ix.ri, iy.ri)
            };
            int64 cx[4] = {ix.L, ix.L, ix.R, ix.R};
            int64 cy[4] = {iy.L, iy.R, iy.L, iy.R};
            int64 ans = INF64;
            for (int k = 0; k < 4; ++k) {
                int64 d = distNode[ids[k]];
                if (d >= INF64 / 2) continue;
                ans = min(ans, d + llabs(x - cx[k]) + llabs(y - cy[k]));
            }
            return ans >= INF64 / 2 ? -1 : ans;
        }

        if (x < leftBound && y >= bottomBound && y <= topBound) return (leftBound - x) + leftBoundaryDist(y);
        if (x > rightBound && y >= bottomBound && y <= topBound) return (x - rightBound) + rightBoundaryDist(y);
        if (y < bottomBound && x >= leftBound && x <= rightBound) return (bottomBound - y) + bottomBoundaryDist(x);
        if (y > topBound && x >= leftBound && x <= rightBound) return (y - topBound) + topBoundaryDist(x);

        if (x < leftBound && y > topBound) return (leftBound - x) + (y - topBound) + bestTL;
        if (x > rightBound && y > topBound) return (x - rightBound) + (y - topBound) + bestTR;
        if (x < leftBound && y < bottomBound) return (leftBound - x) + (bottomBound - y) + bestBL;
        return (x - rightBound) + (bottomBound - y) + bestBR;
    }

    static inline int64 clampSize(int64 r, int64 h) {
        if (r < 0) return 0;
        if (r >= h) return h + 1;
        return r + 1;
    }

    static inline i128 triPos(int64 r) {
        if (r < 2) return 0;
        return (i128)r * (r - 1) / 2;
    }

    static inline void addEventWindow(int64 *ev, int &cnt, int64 num2) {
        int64 f = floorHalf(num2);
        ev[cnt++] = f - 1;
        ev[cnt++] = f;
        ev[cnt++] = f + 1;
        ev[cnt++] = f + 2;
    }

    static i128 evalCellCount(int64 w, int64 h, int64 a, int64 b, int64 c, int64 d, int64 m) {
        int64 cuts[24];
        int cnt = 0;
        auto pushCut = [&](int64 x) {
            if (x < 0) x = 0;
            if (x > w + 1) x = w + 1;
            cuts[cnt++] = x;
        };

        pushCut(0);
        pushCut(w + 1);

        int64 xb = c + w - a;
        int64 fx = floorHalf(xb);
        pushCut(fx);
        pushCut(fx + 1);
        pushCut((xb + 1) / 2);
        pushCut((xb + 1) / 2 + 1);

        int64 xt = d + w - b;
        int64 ft = floorHalf(xt);
        pushCut(ft);
        pushCut(ft + 1);
        pushCut((xt + 1) / 2);
        pushCut((xt + 1) / 2 + 1);

        pushCut(m - a - h);
        pushCut(m - a + 1);
        pushCut(c + w - m);
        pushCut(c + w + h - m);
        pushCut(m - b - h);
        pushCut(m - b + 1);
        pushCut(d + w - m);
        pushCut(d + w + h - m);

        sort(cuts, cuts + cnt);
        cnt = int(unique(cuts, cuts + cnt) - cuts);

        auto S = [&](int64 u) -> int64 {
            int64 bot = max(m - a - u, m - c - (w - u));
            int64 top = max(m - b - u, m - d - (w - u));
            return clampSize(bot, h) + clampSize(top, h);
        };

        i128 total = 0;
        for (int i = 0; i + 1 < cnt; ++i) {
            int64 l = cuts[i], r = cuts[i + 1] - 1;
            if (l > r) continue;
            int64 sl = S(l);
            int64 slope = (l < r ? S(l + 1) - sl : 0);
            int64 sr = sl + slope * (r - l);
            if (sl <= h + 1 && sr <= h + 1) {
                total += (i128)(sl + sr) * (r - l + 1) / 2;
            } else if (sl >= h + 1 && sr >= h + 1) {
                total += (i128)(h + 1) * (r - l + 1);
            } else if (slope > 0) {
                int64 k = (h + 1 - sl) / slope;
                int64 mid = min(r, l + k);
                total += (i128)(sl + (sl + slope * (mid - l))) * (mid - l + 1) / 2;
                total += (i128)(h + 1) * (r - mid);
            } else {
                int64 k = (sl - (h + 1)) / (-slope);
                int64 mid = min(r, l + k);
                total += (i128)(h + 1) * (mid - l + 1);
                if (mid + 1 <= r) {
                    int64 v1 = sl + slope * (mid + 1 - l);
                    total += (i128)(v1 + sr) * (r - mid) / 2;
                }
            }
        }
        return total;
    }

    static i128 evalSideCount(int64 len, int64 dL, int64 dR, int64 m) {
        int64 cuts[16];
        int cnt = 0;
        auto pushCut = [&](int64 x) {
            if (x < 0) x = 0;
            if (x > len + 1) x = len + 1;
            cuts[cnt++] = x;
        };

        pushCut(0);
        pushCut(len + 1);

        int64 sw = dR + len - dL;
        int64 fsw = floorHalf(sw);
        pushCut(fsw);
        pushCut(fsw + 1);
        pushCut((sw + 1) / 2);
        pushCut((sw + 1) / 2 + 1);

        pushCut(m - dL + 1);
        pushCut(dR + len - m);
        pushCut(m - dR + 1);
        pushCut(dL + len - m);

        sort(cuts, cuts + cnt);
        cnt = int(unique(cuts, cuts + cnt) - cuts);

        auto F = [&](int64 i) -> int64 {
            return max<int64>(0, m - min(dL + i, dR + len - i));
        };

        i128 total = 0;
        for (int i = 0; i + 1 < cnt; ++i) {
            int64 l = cuts[i], r = cuts[i + 1] - 1;
            if (l > r) continue;
            int64 fl = F(l);
            int64 slope = (l < r ? F(l + 1) - fl : 0);
            int64 fr = fl + slope * (r - l);
            total += (i128)(fl + fr) * (r - l + 1) / 2;
        }
        return total;
    }

    static inline tuple<i128, i128, i128> quadraticFromValues(int64 x0, i128 f0, i128 f1, i128 f2) {
        i128 A2 = f2 - 2 * f1 + f0;
        i128 B2 = 2 * (f1 - f0) - A2 * (2 * (i128)x0 + 1);
        i128 C2 = 2 * f0 - A2 * (i128)x0 * x0 - B2 * x0;
        return {A2, B2, C2};
    }

    static inline void addCellPiece(const int64 *U, int Uc, vector<i128> &diffA, vector<i128> &diffB,
                                    vector<i128> &diffC, int64 Lm, int64 Rm,
                                    int64 w, int64 h, int64 a, int64 b, int64 c, int64 d) {
        if (Lm > Rm) return;
        int l = firstGE(U, Uc, Lm);
        if (l >= Uc) return;
        int r1 = firstGT(U, Uc, l, Rm);
        if (l >= r1) return;
        int r = r1 - 1;
        if (r - l + 1 <= 2) {
            for (int idx = l; idx <= r; ++idx) {
                i128 val = evalCellCount(w, h, a, b, c, d, U[idx]);
                diffC[idx] += 2 * val;
                diffC[idx + 1] -= 2 * val;
            }
            return;
        }
        int64 x0 = U[l];
        i128 f0 = evalCellCount(w, h, a, b, c, d, x0);
        i128 f1 = evalCellCount(w, h, a, b, c, d, x0 + 1);
        i128 f2 = evalCellCount(w, h, a, b, c, d, x0 + 2);
        auto [A2, B2, C2] = quadraticFromValues(x0, f0, f1, f2);
        diffA[l] += A2; diffA[r + 1] -= A2;
        diffB[l] += B2; diffB[r + 1] -= B2;
        diffC[l] += C2; diffC[r + 1] -= C2;
    }

    static inline void addSidePiece(const int64 *U, int Uc, vector<i128> &diffA, vector<i128> &diffB,
                                    vector<i128> &diffC, int64 Lm, int64 Rm,
                                    int64 len, int64 dL, int64 dR) {
        if (Lm > Rm) return;
        int l = firstGE(U, Uc, Lm);
        if (l >= Uc) return;
        int r1 = firstGT(U, Uc, l, Rm);
        if (l >= r1) return;
        int r = r1 - 1;
        if (r - l + 1 <= 2) {
            for (int idx = l; idx <= r; ++idx) {
                i128 val = evalSideCount(len, dL, dR, U[idx]);
                diffC[idx] += 2 * val;
                diffC[idx + 1] -= 2 * val;
            }
            return;
        }
        int64 x0 = U[l];
        i128 f0 = evalSideCount(len, dL, dR, x0);
        i128 f1 = evalSideCount(len, dL, dR, x0 + 1);
        i128 f2 = evalSideCount(len, dL, dR, x0 + 2);
        auto [A2, B2, C2] = quadraticFromValues(x0, f0, f1, f2);
        diffA[l] += A2; diffA[r + 1] -= A2;
        diffB[l] += B2; diffB[r + 1] -= B2;
        diffC[l] += C2; diffC[r + 1] -= C2;
    }

    static inline void addTriPiece(const int64 *U, int Uc, vector<i128> &diffA, vector<i128> &diffB,
                                   vector<i128> &diffC, int64 Lm, int64 Rm, int64 C) {
        if (Lm > Rm) return;
        int l = firstGE(U, Uc, Lm);
        if (l >= Uc) return;
        int r1 = firstGT(U, Uc, l, Rm);
        if (l >= r1) return;
        int r = r1 - 1;
        if (r - l + 1 <= 2) {
            for (int idx = l; idx <= r; ++idx) {
                i128 val = triPos(U[idx] - C);
                diffC[idx] += 2 * val;
                diffC[idx + 1] -= 2 * val;
            }
            return;
        }
        int64 x0 = U[l];
        i128 f0 = triPos(x0 - C);
        i128 f1 = triPos(x0 + 1 - C);
        i128 f2 = triPos(x0 + 2 - C);
        auto [A2, B2, C2] = quadraticFromValues(x0, f0, f1, f2);
        diffA[l] += A2; diffA[r + 1] -= A2;
        diffB[l] += B2; diffB[r + 1] -= B2;
        diffC[l] += C2; diffC[r + 1] -= C2;
    }
    static inline i128 evalSingleCornerCell(int64 w, int64 h, int64 base, int64 m) {
        int64 r = m - base;
        if (r < 0) return 0;
        if (r >= w + h) return (i128)(w + 1) * (h + 1);
        int64 lo = min(w, h), hi = max(w, h);
        if (r <= lo) return (i128)(r + 1) * (r + 2) / 2;
        if (r <= hi) return (i128)(lo + 1) * (r + 1) - (i128)lo * (lo + 1) / 2;
        int64 t = w + h - r - 1;
        return (i128)(w + 1) * (h + 1) - (i128)(t + 1) * (t + 2) / 2;
    }

    static inline void addSingleCornerPiece(const int64 *U, int Uc, vector<i128> &diffA, vector<i128> &diffB,
                                            vector<i128> &diffC, int64 Lm, int64 Rm,
                                            int64 w, int64 h, int64 base) {
        if (Lm > Rm) return;
        int l = firstGE(U, Uc, Lm);
        if (l >= Uc) return;
        int r1 = firstGT(U, Uc, l, Rm);
        if (l >= r1) return;
        int r = r1 - 1;
        if (r - l + 1 <= 2) {
            for (int idx = l; idx <= r; ++idx) {
                i128 val = evalSingleCornerCell(w, h, base, U[idx]);
                diffC[idx] += 2 * val;
                diffC[idx + 1] -= 2 * val;
            }
            return;
        }
        int64 x0 = U[l];
        i128 f0 = evalSingleCornerCell(w, h, base, x0);
        i128 f1 = evalSingleCornerCell(w, h, base, x0 + 1);
        i128 f2 = evalSingleCornerCell(w, h, base, x0 + 2);
        auto [A2, B2, C2] = quadraticFromValues(x0, f0, f1, f2);
        diffA[l] += A2; diffA[r + 1] -= A2;
        diffB[l] += B2; diffB[r + 1] -= B2;
        diffC[l] += C2; diffC[r + 1] -= C2;
    }

    void solveType1(FastScanner &fs, string &out) {
        out.reserve((size_t)q * 24);
        for (int i = 0; i < q; ++i) {
            int64 x, y;
            fs.readInt(x);
            fs.readInt(y);
            appendInt64(out, answerType1Point(x, y));
        }
    }

    void solveType2(FastScanner &fs, string &out) {
        vector<int64> queryM(q);
        for (int i = 0; i < q; ++i) fs.readInt(queryM[i]);

        vector<int64> uniqM = queryM;
        sort(uniqM.begin(), uniqM.end());
        uniqM.erase(unique(uniqM.begin(), uniqM.end()), uniqM.end());
        int Uc = (int)uniqM.size();
        const int64 *U = uniqM.data();
        int64 minQ = U[0], maxQ = U[Uc - 1];

        vector<i128> diffA(Uc + 1), diffB(Uc + 1), diffC(Uc + 1);

        for (int i = 0; i < K; ++i) {
            const Interval &ix = xInts[i];
            for (int j = 0; j < L; ++j) {
                if (blocked[cellId(i, j)]) continue;
                const Interval &iy = yInts[j];
                int64 a = distNode[nodeId(ix.li, iy.li)];
                if (a >= INF64 / 2) continue;
                int64 b = distNode[nodeId(ix.li, iy.ri)];
                int64 c = distNode[nodeId(ix.ri, iy.li)];
                int64 d = distNode[nodeId(ix.ri, iy.ri)];
                int64 w = ix.R - ix.L;
                int64 h = iy.R - iy.L;

                int64 base = -1;
                if (b == a + h && c == a + w && d == a + w + h) base = a;
                else if (a == b + h && d == b + w && c == b + w + h) base = b;
                else if (a == c + w && d == c + h && b == c + w + h) base = c;
                else if (c == d + h && b == d + w && a == d + w + h) base = d;

                if (base != -1) {
                    int64 lo = min(w, h), hi = max(w, h);
                    int64 ev[8];
                    int ec = 0;
                    ev[ec++] = minQ - 1;
                    ev[ec++] = maxQ;
                    ev[ec++] = base - 1;
                    ev[ec++] = base + lo;
                    ev[ec++] = base + hi;
                    ev[ec++] = base + w + h;
                    sort(ev, ev + ec);
                    ec = int(unique(ev, ev + ec) - ev);
                    for (int z = 0; z + 1 < ec; ++z) {
                        int64 Lm = max(minQ, ev[z] + 1);
                        int64 Rm = min(maxQ, ev[z + 1]);
                        addSingleCornerPiece(U, Uc, diffA, diffB, diffC, Lm, Rm, w, h, base);
                    }
                } else {
                    int64 ev[48];
                    int ec = 0;
                    ev[ec++] = minQ - 1;
                    ev[ec++] = maxQ;
                    addEventWindow(ev, ec, 2 * a);
                    addEventWindow(ev, ec, 2 * b);
                    addEventWindow(ev, ec, 2 * c);
                    addEventWindow(ev, ec, 2 * d);
                    addEventWindow(ev, ec, a + b + h);
                    addEventWindow(ev, ec, a + c + w);
                    addEventWindow(ev, ec, b + d + w);
                    addEventWindow(ev, ec, c + d + h);
                    addEventWindow(ev, ec, a + d + w + h);
                    addEventWindow(ev, ec, b + c + w + h);
                    sort(ev, ev + ec);
                    ec = int(unique(ev, ev + ec) - ev);

                    for (int z = 0; z + 1 < ec; ++z) {
                        int64 Lm = max(minQ, ev[z] + 1);
                        int64 Rm = min(maxQ, ev[z + 1]);
                        addCellPiece(U, Uc, diffA, diffB, diffC, Lm, Rm, w, h, a, b, c, d);
                    }
                }
            }
        }

        for (int j = 0; j < L; ++j) {
            int64 len = yInts[j].R - yInts[j].L;
            for (int side = 0; side < 2; ++side) {
                int64 dL = (side == 0 ? leftLoDist[j] : rightLoDist[j]);
                int64 dR = (side == 0 ? leftHiDist[j] : rightHiDist[j]);
                int64 ev[16];
                int ec = 0;
                ev[ec++] = minQ - 1;
                ev[ec++] = maxQ;
                addEventWindow(ev, ec, 2 * dL);
                addEventWindow(ev, ec, 2 * dR);
                addEventWindow(ev, ec, dL + dR + len);
                sort(ev, ev + ec);
                ec = int(unique(ev, ev + ec) - ev);
                for (int z = 0; z + 1 < ec; ++z) {
                    int64 Lm = max(minQ, ev[z] + 1);
                    int64 Rm = min(maxQ, ev[z + 1]);
                    addSidePiece(U, Uc, diffA, diffB, diffC, Lm, Rm, len, dL, dR);
                }
            }
        }

        for (int i = 0; i < K; ++i) {
            int64 len = xInts[i].R - xInts[i].L;
            for (int side = 0; side < 2; ++side) {
                int64 dL = (side == 0 ? topLoDist[i] : bottomLoDist[i]);
                int64 dR = (side == 0 ? topHiDist[i] : bottomHiDist[i]);
                int64 ev[16];
                int ec = 0;
                ev[ec++] = minQ - 1;
                ev[ec++] = maxQ;
                addEventWindow(ev, ec, 2 * dL);
                addEventWindow(ev, ec, 2 * dR);
                addEventWindow(ev, ec, dL + dR + len);
                sort(ev, ev + ec);
                ec = int(unique(ev, ev + ec) - ev);
                for (int z = 0; z + 1 < ec; ++z) {
                    int64 Lm = max(minQ, ev[z] + 1);
                    int64 Rm = min(maxQ, ev[z + 1]);
                    addSidePiece(U, Uc, diffA, diffB, diffC, Lm, Rm, len, dL, dR);
                }
            }
        }

        for (int64 C : {bestTL, bestTR, bestBL, bestBR}) {
            int64 Lm = max<int64>(minQ, C + 2);
            addTriPiece(U, Uc, diffA, diffB, diffC, Lm, maxQ, C);
        }

        unordered_map<int64, int64> ansByM;
        ansByM.reserve(Uc * 2 + 1);
        i128 curA = 0, curB = 0, curC = 0;
        for (int i = 0; i < Uc; ++i) {
            curA += diffA[i];
            curB += diffB[i];
            curC += diffC[i];
            i128 m = U[i];
            i128 val2 = curA * m * m + curB * m + curC;
            ansByM[U[i]] = (int64)(val2 / 2);
        }

        out.reserve((size_t)q * 24);
        for (int i = 0; i < q; ++i) appendInt64(out, ansByM[queryM[i]]);
    }
};

int main() {
    FastScanner fs;
    Solver solver;
    solver.readInput(fs);
    solver.preprocess();

    string out;
    if (solver.t == 1) solver.solveType1(fs, out);
    else solver.solveType2(fs, out);
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}