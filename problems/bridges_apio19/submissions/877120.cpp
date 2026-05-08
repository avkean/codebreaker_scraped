#include <bits/stdc++.h>
using namespace std;

#define MOD1 1000000007
#define MOD2 998244353
#define fir first
#define sec second

#define pushf push_front
#define pushb push_back
#define popf pop_front
#define popb pop_back
#define mp make_pair
#define all(a) a.begin(), a.end()
#define lbound(v, x) lower_bound(all(v), x) - v.begin()
#define ubound(v, x) upper_bound(all(v), x) - v.begin()
#define chmax(a, b) a = max(a, b)
#define chmin(a, b) a = min(a, b);

#define FOR1(a) for (int _ = 0; _ < (a); ++_)
#define FOR2(i, a) for (int i = 0; i < (a); ++i)
#define FOR3(i, a, b) for (int i = (a); i < (b); ++i)
#define RFOR1(a) for (int _ = (a)-1; _ >= 0; --_)
#define RFOR2(i, a) for (int i = (a)-1; i >= 0; --i)
#define RFOR3(i, a, b) for (int i = (b)-1; i >= (a); --i)
#define overload3(a, b, c, d, ...) d
// Always choose the fourth argument to call. Hence, which function to call is determined by the number of given arguments.
#define REP(...) overload3(__VA_ARGS__, FOR3, FOR2, FOR1)(__VA_ARGS__)
#define RREP(...) overload3(__VA_ARGS__, RFOR3, RFOR2, RFOR1)(__VA_ARGS__)

typedef long long ll;
typedef pair<int, int> pii;
typedef vector<int> vi;
typedef pair<ll, ll> pll;
typedef vector<ll> vll;
typedef vector<bool> vb;
typedef vector<char> vc;
typedef vector<string> vs;
typedef vector<pii> vpii;
typedef vector<pll> vpll;
typedef vector<vi> vvi;
typedef vector<vll> vvll;
typedef vector<vb> vvb;
typedef vector<vc> vvc;
typedef vector<vpii> vvpii;
typedef vector<vpll> vvpll;
typedef queue<int> qi;
typedef queue<ll> qll;
typedef queue<pii> qpii;
typedef queue<pll> qpll;
typedef deque<int> dqi;
typedef deque<ll> dqll;
typedef deque<pii> dqpii;
typedef deque<pll> dqpll;
typedef priority_queue<int> pqi;
typedef priority_queue<ll> pqll;
typedef priority_queue<pii> pqpii;
typedef priority_queue<pll> pqpll;
typedef priority_queue<int, vi, greater<int> > r_pqi;
typedef priority_queue<ll, vll, greater<ll> > r_pqll;
typedef priority_queue<pii, vpii, greater<pii> > r_pqpii;
typedef priority_queue<pll, vpll, greater<pll> > r_pqpll;

struct UFDS {
    vi p, sz;
    vpii his_p;
    vpii his_sz;

    UFDS(int n = 0) {
        p.resize(n);
        iota(all(p), 0);
        sz.assign(n, 1);
    }

    int find(int x) {
        while (p[x] != x) x = p[x];
        return x;
    }

    void merge(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) {
            return;
        }
        if (sz[a] < sz[b]) swap(a, b);
        his_p.pushb({b, p[b]});
        his_sz.pushb({a, sz[a]});
        p[b] = a;
        sz[a] += sz[b];
    }

    void rollback(int num) {
        while ((int)his_p.size() > num) {
            p[his_p.back().fir] = his_p.back().sec;
            sz[his_sz.back().fir] = his_sz.back().sec;
            his_p.popb();
            his_sz.popb();
        }
    }
};

int n, m;
int B;

struct query {
    int x, y, id;
};

bool cmp(const query& a, const query& b) {
    return a.y > b.y;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> n >> m;
    vector<array<int, 3>> edges(m); // {weight, u, v}
    REP(i, m) {
        cin >> edges[i][1] >> edges[i][2] >> edges[i][0];
        edges[i][1]--, edges[i][2]--;
    }

    int q;
    cin >> q;
    vi op(q);
    vector<query> qry(q);
    REP(i, q) {
        cin >> op[i] >> qry[i].x >> qry[i].y;
        qry[i].x--;
        qry[i].id = i;
    }

    B = 800;
    vi ans(q, -1);
    int block = (q - 1) / B + 1;
    bitset<100005> vary;

    REP(bck, block) {
        int l = bck * B, r = min(q, (bck + 1) * B);
        vi old;
        vi upd;
        vector<query> res;
        REP(i, l, r) {
            if (op[i] == 1) {
                int e = qry[i].x;
                if (!vary[e]) {
                    vary.set(e);
                    upd.push_back(e);
                }
            } else {
                res.push_back(qry[i]);
            }
        }

        REP(i, m) {
            if (!vary[i]) old.push_back(i);
        }
        sort(all(res), cmp);
        sort(all(old), [&](int a, int b) {
            return edges[a][0] > edges[b][0];
        });

        vvi add(r - l);
        REP(i, l, r) {
            if (op[i] == 1) {
                edges[qry[i].x][0] = qry[i].y;
				vary.reset(qry[i].x);
            } else {
                for (int e : upd) {
                    if (edges[e][0] >= qry[i].y) add[i - l].pushb(e);
                }
            }
        }

        UFDS ds(n);
        int num = 0, len = (int)old.size();

        for (auto& ask : res) {
            while (num < len && edges[old[num]][0] >= ask.y) {
                ds.merge(edges[old[num]][1], edges[old[num]][2]);
                num++;
            }

            int snap = (int)ds.his_p.size();
            for (int e : add[ask.id - l]) {
                ds.merge(edges[e][1], edges[e][2]);
            }

            ans[ask.id] = ds.sz[ds.find(ask.x)];
            ds.rollback(snap);
        }

        REP(i, l, r) {
            if (op[i] == 1) edges[qry[i].x][0] = qry[i].y;
        }
    }

    REP(i, q) {
        if (ans[i] != -1) cout << ans[i] << '\n';
    }
}