#include <bits/stdc++.h>
using namespace std;

using ll = long long;
constexpr ll NEG_INF = -4'000'000'000'000'000'000LL;

struct Line {
    ll a, b;
};

inline ll eval_line(const Line &ln, ll x) {
    return (ll)((__int128)ln.a * x + ln.b);
}

struct CoverNode {
    int left, right, line;
};

struct MaxNode {
    int left, right;
    ll mx;
};

vector<Line> lines;
vector<CoverNode> pos_cov, neg_cov;
vector<MaxNode> pos_end, neg_start;

inline int clone_cov(vector<CoverNode> &t, int from = 0) {
    t.push_back(t[from]);
    return (int)t.size() - 1;
}

inline int clone_max(vector<MaxNode> &t, int from = 0) {
    t.push_back(t[from]);
    return (int)t.size() - 1;
}

int cov_insert(vector<CoverNode> &t, int node, ll l, ll r, int id) {
    if (!node) {
        int u = clone_cov(t);
        t[u].line = id;
        return u;
    }

    int u = clone_cov(t, node);
    int cur = t[u].line;
    if (!cur) {
        t[u].line = id;
        return u;
    }

    ll nl = eval_line(lines[id], l), nr = eval_line(lines[id], r);
    ll cl = eval_line(lines[cur], l), cr = eval_line(lines[cur], r);

    if (nl >= cl && nr >= cr) {
        t[u].line = id;
        return u;
    }
    if (nl <= cl && nr <= cr) return u;

    if (l == r) {
        if (nl > cl) t[u].line = id;
        return u;
    }

    ll m = (l + r) >> 1;
    bool left_better = eval_line(lines[id], l) > eval_line(lines[t[u].line], l);
    bool mid_better = eval_line(lines[id], m) > eval_line(lines[t[u].line], m);

    if (mid_better) swap(t[u].line, id);

    if (left_better != mid_better) {
        t[u].left = cov_insert(t, t[u].left, l, m, id);
    } else {
        t[u].right = cov_insert(t, t[u].right, m + 1, r, id);
    }
    return u;
}

int cov_add_segment(vector<CoverNode> &t, int node, ll l, ll r, ll ql, ll qr, int id) {
    if (qr < l || r < ql) return node;

    int u = clone_cov(t, node);
    if (ql <= l && r <= qr) {
        return cov_insert(t, u, l, r, id);
    }

    ll m = (l + r) >> 1;
    if (ql <= m) t[u].left = cov_add_segment(t, t[u].left, l, m, ql, qr, id);
    if (qr > m) t[u].right = cov_add_segment(t, t[u].right, m + 1, r, ql, qr, id);
    return u;
}

ll cov_query_point(const vector<CoverNode> &t, int node, ll l, ll r, ll x) {
    if (!node) return NEG_INF;

    ll ans = t[node].line ? eval_line(lines[t[node].line], x) : NEG_INF;
    if (l == r) return ans;

    ll m = (l + r) >> 1;
    if (x <= m) return max(ans, cov_query_point(t, t[node].left, l, m, x));
    return max(ans, cov_query_point(t, t[node].right, m + 1, r, x));
}

int max_point_update(vector<MaxNode> &t, int node, ll l, ll r, ll x, ll val) {
    int u = clone_max(t, node);
    t[u].mx = max(t[u].mx, val);

    if (l == r) return u;

    ll m = (l + r) >> 1;
    if (x <= m) t[u].left = max_point_update(t, t[u].left, l, m, x, val);
    else t[u].right = max_point_update(t, t[u].right, m + 1, r, x, val);
    return u;
}

ll max_range_query(const vector<MaxNode> &t, int node, ll l, ll r, ll ql, ll qr) {
    if (!node || qr < l || r < ql) return NEG_INF;
    if (ql <= l && r <= qr) return t[node].mx;

    ll m = (l + r) >> 1;
    ll ans = NEG_INF;
    if (ql <= m) ans = max(ans, max_range_query(t, t[node].left, l, m, ql, qr));
    if (qr > m) ans = max(ans, max_range_query(t, t[node].right, m + 1, r, ql, qr));
    return ans;
}

inline ll floor_div(ll a, ll b) {
    ll q = a / b, r = a % b;
    if (r < 0) --q;
    return q;
}

inline ll ceil_div(ll a, ll b) {
    ll q = a / b, r = a % b;
    if (r > 0) ++q;
    return q;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll N;
    int Q;
    cin >> N >> Q;

    lines.reserve(Q + 1);

    // Big enough to avoid costly reallocations on typical worst cases.
    pos_cov.reserve(12'000'000);
    neg_cov.reserve(12'000'000);
    pos_end.reserve(1'700'000);
    neg_start.reserve(1'700'000);

    lines.push_back({0, NEG_INF});
    pos_cov.push_back({0, 0, 0});
    neg_cov.push_back({0, 0, 0});
    pos_end.push_back({0, 0, NEG_INF});
    neg_start.push_back({0, 0, NEG_INF});

    vector<int> root_pos_cov(Q + 1, 0), root_neg_cov(Q + 1, 0);
    vector<int> root_pos_end(Q + 1, 0), root_neg_start(Q + 1, 0);

    ll last_ans = 0;
    int cnt = 1;

    for (int qi = 0; qi < Q; ++qi) {
        int type;
        cin >> type;

        if (type == 1) {
            int v;
            ll lp, rp;
            cin >> v >> lp >> rp;

            ll l = lp ^ last_ans;
            ll r = rp ^ last_ans;
            if (l > r) swap(l, r);

            ll ans = 0;
            ans = max(ans, cov_query_point(pos_cov, root_pos_cov[v], 1, N, r));
            if (l <= r - 1) ans = max(ans, max_range_query(pos_end, root_pos_end[v], 1, N, l, r - 1));
            ans = max(ans, cov_query_point(neg_cov, root_neg_cov[v], 1, N, l));
            if (l + 1 <= r) ans = max(ans, max_range_query(neg_start, root_neg_start[v], 1, N, l + 1, r));

            cout << ans << '\n';
            last_ans = ans;
        } else {
            int v;
            ll lp, rp, a, b;
            cin >> v >> lp >> rp >> a >> b;

            ll l = lp ^ last_ans;
            ll r = rp ^ last_ans;
            if (l > r) swap(l, r);

            root_pos_cov[cnt] = root_pos_cov[v];
            root_neg_cov[cnt] = root_neg_cov[v];
            root_pos_end[cnt] = root_pos_end[v];
            root_neg_start[cnt] = root_neg_start[v];

            if (a >= 0) {
                if (a == 0) {
                    if (b > 0) {
                        lines.push_back({a, b});
                        int id = (int)lines.size() - 1;
                        root_pos_cov[cnt] = cov_add_segment(pos_cov, root_pos_cov[v], 1, N, l, r, id);
                        root_pos_end[cnt] = max_point_update(pos_end, root_pos_end[v], 1, N, r, b);
                    }
                } else {
                    ll vr = (ll)((__int128)a * r + b);
                    if (vr > 0) {
                        ll nl = max(l, floor_div(-b, a) + 1);
                        if (nl <= r) {
                            lines.push_back({a, b});
                            int id = (int)lines.size() - 1;
                            root_pos_cov[cnt] = cov_add_segment(pos_cov, root_pos_cov[v], 1, N, nl, r, id);
                            root_pos_end[cnt] = max_point_update(pos_end, root_pos_end[v], 1, N, r, vr);
                        }
                    }
                }
            } else {
                ll vl = (ll)((__int128)a * l + b);
                if (vl > 0) {
                    ll nr = min(r, ceil_div(b, -a) - 1);
                    if (l <= nr) {
                        lines.push_back({a, b});
                        int id = (int)lines.size() - 1;
                        root_neg_cov[cnt] = cov_add_segment(neg_cov, root_neg_cov[v], 1, N, l, nr, id);
                        root_neg_start[cnt] = max_point_update(neg_start, root_neg_start[v], 1, N, l, vl);
                    }
                }
            }

            ++cnt;
        }
    }

    return 0;
}