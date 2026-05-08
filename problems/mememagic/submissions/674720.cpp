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

#define FOR1(a) for (int _ = 0; _ < a; ++_)
#define FOR2(i, a) for (int i = 0; i < a; ++i)
#define FOR3(i, a, b) for (int i = a; i < b; ++i)
#define RFOR1(a) for (int _ = (a)-1; _ >= 0; --_)
#define RFOR2(i, a) for (int i = (a)-1; i >= 0; --i)
#define RFOR3(i, a, b) for (int i = (b)-1; i >= a; --i)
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

/*
  Time complexity: O(n log C), where C = 2*maxAbs (Li Chao tree height).
*/


static const ll inf = 3e18;

// Provided Li Chao Tree line/node definitions:
struct line {
    ll m, c;
    line() {
        m = 0;
        c = -inf; // −3e18
    }
    line(ll _m, ll _c) : m(_m), c(_c) {}
    ll operator()(ll x) const {
        return m * x + c;
    }
};

double intersect(line a, line b) {
    // returns x-coordinate where a(x)=b(x), assuming a.m != b.m
    return (double)(b.c - a.c) / (double)(a.m - b.m);
}

struct node {
    ll s, e, m;
    line val;
    node *l, *r;
    node(ll _s, ll _e) {
        s = _s;
        e = _e;
        m = (s + e) >> 1;
        val = line();
        l = nullptr;
        r = nullptr;
    }
    void update(line a) {
        if (val.m > a.m) {
            swap(val, a);
        }
        if (s == e) {
            if (val((ll) s) <= a((ll) s)) {
                val = a;
            }
            return;
        }
        // At midpoint, compare which line is better:
        if (val((ll) m) <= a((ll) m)) {
            // new line a is better on [m..e] (or at least at m),
            // so push the old line down to left child
            if (!l) {
                l = new node(s, m);
            }
            swap(a, val);
            l->update(a);
        }
        else {
            // current val is better at m, so a might be better on [m+1..e]
            if (!r) {
                r = new node(m + 1, e);
            }
            r->update(a);
        }
    }
    ll query(ll x) const {
        ll res = val(x);
        if (s == e) {
            return res;
        }
        if (x <= m) {
            if (!l) return res;
            return max(res, l->query(x));
        } else {
            if (!r) return res;
            return max(res, r->query(x));
        }
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vll a(n+1);
    REP(i, 1, n+1) {
        cin >> a[i];
    }

    // 1) Compute prefix sums
    vll prefix(n+1, 0);
    REP(i, 1, n+1) {
        prefix[i] = prefix[i-1] + a[i];
    }

    // 2) Determine x-query domain = [−maxAbs..+maxAbs]
    ll maxAbs = 0;
    REP(i, 1, n+1){
        maxAbs = max(maxAbs, llabs(a[i]));
    }
    ll domainL = -maxAbs;
    ll domainR =  maxAbs;

    // 3) Prepare Li Chao trees
    node* rootLeft  = new node(domainL, domainR);
    node* rootRight = new node(domainL, domainR);

    // 4) Compute M1[j] using rootLeft(if we were to move an element to the left)
    vll M1(n+1, -inf);
	M1[1] = -inf;
    REP(i, 2, n+1) {
		// Insert line: f_i(x) = i*x - prefix[i-1]
		line ln((ll)i - 1, -prefix[i-2]);
		rootLeft->update(ln);
		// Query at x = a[j]
		M1[i] = rootLeft->query(a[i]);
    }

    // 5) Compute M2[j] using rootRight(if we were to move an element to the right)
    vll M2(n+1, -inf);
	M2[n] = -inf;
    RREP(i, 1, n) {
		// Insert line: g_i(x') = (-i)*x' - prefix[i]
		line ln((i + 1), -prefix[i + 1]);
		rootRight->update(ln);
		// Query at x' = -a[j]
		M2[i] = rootRight->query(a[i]);
    }

    // 6) Compute ans over all j
    ll ans = 0;
    REP(i, 1, n+1) {
        ll bestLeft = -inf, bestRight = -inf;
        if(M1[i] > -inf){
            // Δ_left(j) = prefix[j−1] - a[j]*j + M1[j]
            bestLeft = prefix[i-1] - a[i] * i + M1[i];
        }
        if(M2[i] > -inf){
            // Δ_right(j) = prefix[j] - a[j]*j + M2[j]
            bestRight = prefix[i] - a[i] * i + M2[i];
        }
        ll bestJ = max(bestLeft, bestRight);
        ans = max(ans, bestJ);
    }

	REP(i, 1, n+1) {
		ans += a[i] * i;
	}
    cout << ans << "\n";
    return 0;
}
