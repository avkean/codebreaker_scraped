#include <bits/stdc++.h>
using namespace std;

template<typename T>
ostream& operator<<(ostream& os, const vector<T>& v) {
    os << "[";
    for (int i = 0; i < v.size(); ++i) os << v[i] << (i == v.size() - 1 ? "" : ", ");
    return os << "]";
}
void dbg_out() { cerr << endl; }
template<typename Head, typename... Tail>
void dbg_out(Head H, Tail... T) { cerr << ' ' << H; dbg_out(T...); }
#define dbg(...) cerr << "(" << #__VA_ARGS__ << "):", dbg_out(__VA_ARGS__)

typedef long long int ll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef long double ld;
//#define mp make_pair
#define pb push_back
#define eb emplace_back
#define ti tuple<ll,ll,ll>
#define ff first 
#define ss second
#define rep(i,a,b) for(ll i=(a); i<(b); i++)
#define all(x) x.begin(),x.end()
#define sz(a) ((int) (a).size())
#define nl '\n'
#define cma <<','<<
ll mod = 1e9 + 7;
ll inf = 1e18;
const int maxn = 1e5+5;
const ll lg = 20;
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
// inline ld gen_random(ld l, ld r) {
//     return uniform_real_distribution<ld>(l, r)(rng);
// }

struct segtree {
    int n;
    vector<ll> sum, cnt;

    segtree() {}
    segtree(int _n) {
        n = _n;
        sum.assign(4 * n + 5, 0);
        cnt.assign(4 * n + 5, 0);
    }

    void up(int p, int l, int r, int id, ll v) {
        if (l == r) {
            sum[p] += v;
            if (v > 0) cnt[p]++;
            else cnt[p]--;
            return;
        }
        int m = (l + r) / 2;
        if (id <= m) up(2 * p, l, m, id, v);
        else up(2 * p + 1, m + 1, r, id, v);
        sum[p] = sum[2 * p] + sum[2 * p + 1];
        cnt[p] = cnt[2 * p] + cnt[2 * p + 1];
    }

    void up(int id, ll v) {
        up(1, 0, n - 1, id, v);
    }

    ll qry(int p, int l, int r, int x, int y, int k) { // get sum of largest k
        if (k <= 0 || cnt[p] == 0) return 0;
        if (l == r) {
            return 1LL * k * (sum[p] / cnt[p]);
        }
        int m = (l + r) / 2;
        if (cnt[2 * p + 1] >= k) {
            return qry(2 * p + 1, m + 1, r, m + 1, y, k);
        } else {
            return sum[2 * p + 1] + qry(2 * p, l, m, x, m, k - cnt[2 * p + 1]);
        }
    }

    ll qry(int x, int y, int k) {
        return qry(1, 0, n - 1, x, y, k);
    }
};

struct Q{
	int l, r, mid;
	int optl, optr;
};

int main(){ 
    ios::sync_with_stdio(0);
    cin.tie(0);

	int n, m;
	cin >> n >> m;

	vector<pll> temp;
	rep(i, 0, n) {
		ll v, c;
		cin >> v >> c;
		temp.emplace_back(c, v);
	}
	sort(all(temp));

	vector<ll> v(n), c(n);
	vector<ll> vals;
	unordered_map<ll, int> vid;
	rep(i, 0, n) {
		tie(c[i], v[i]) = temp[i];
		c[i] *= 2;
		vals.pb(v[i]);
	}
	sort(all(vals));
	rep(i, 0, n) {
		vid[vals[i]] = i;
	}

	vector<Q> query;
	query.pb({m - 1, n - 1, 0, 0, n - m});
	vector<ll> ans(n, -inf);
	vector<int> opt(n, -1);

	while (!query.empty()) {
		for (auto& q: query) {
			q.mid = (q.l + q.r) / 2;
		}
		sort(all(query), [&](const Q& x, const Q& y) {
			return x.mid < y.mid;
		});

		segtree root(n);
        auto add = [&](int i) {
            int upd_id = vid[v[i]];
            root.up(upd_id, v[i]);
        };
        auto remove = [&](int i) {
            int upd_id = vid[v[i]];
            root.up(upd_id, -v[i]);
        };

		int lpt = 0, rpt = -1;
		vector<Q> nxt;
		for (auto& q: query) {
			while (rpt < q.mid) {
				rpt++;
				add(rpt);
			}

			while (lpt <= min(q.optr, q.mid - m + 1)) {
				ll cur = root.qry(0, n - 1, m) - c[q.mid] + c[lpt];
				if (cur > ans[q.mid]) {
					ans[q.mid] = cur;
					opt[q.mid] = lpt;
				}

				if (lpt == min(q.optr, q.mid - m + 1)) break;
				remove(lpt);
				lpt++;
			}

			if (q.mid - 1 >= q.l) {
				nxt.pb({q.l, q.mid - 1, -1, q.optl, opt[q.mid]});
			}
			if (q.r >= q.mid + 1) {
				nxt.pb({q.mid + 1, q.r, -1, opt[q.mid], q.optr});
			}
		}

		query = nxt;
	}

	ll high = -inf;
	for (auto x: ans) {
		high = max(high, x);
	}
	cout << high;

}
/*


*/