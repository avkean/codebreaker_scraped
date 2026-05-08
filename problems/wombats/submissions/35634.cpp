#include "wombats.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef long double ld;
#define FOR(i, a, b) for(ll i = (ll)a; i <= (ll)b; i++)
#define DEC(i, a, b) for(ll i = (ll)a; i >= (ll)b; i--)
typedef pair<ll, ll> pi;
typedef pair<pi, ll> pii;
typedef pair<ll, pi> ipi;
typedef pair<pi, pi> pipi;
#define mp make_pair
#define f first
#define s second
typedef vector<ll> vi;
typedef vector<pi> vpi;
typedef vector<pii> vpii;
#define pb push_back
#define pf push_front
#define all(v) v.begin(), v.end()
#define size(v) (ll) v.size()
#define disc(v) sort(all(v)); v.resize(unique(all(v)) - v.begin());
#define memset(x, v) memset(x, v, sizeof x)
#define INF (const ll) (1e9 + 100)
#define LLINF (const ll) 1e18
#define mod (const ll) (1e9 + 7)
#define fastio ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define sandybridge __attribute__((optimize("Ofast"), target("arch=sandybridge")))
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());    //can be used by calling rng() or shuffle(A, A+n, rng)
inline ll rand(ll x, ll y) { ++y; return (rng() % (y-x)) + x; } //inclusive

/*
Credit: http://blog.brucemerry.org.za/2013/07/ioi-2013-day-1-analysis.html
		rs's sub (https://dunjudge.me/analysis/submissions/747826/)
		
The basic idea is a segment tree on rows.
Each node [s, e] stores v[i][j] = min dist to go from (row s, col i) to (row e, col j).
The harder part is how to merge [s, m] and [m+1, e] in O(C^2).
The key obeservation is that if (s, i) -> (e, j) passes through (m, k), 
then (s, a <= i) -> (e, b <= j) will only pass through (m, x <= k), 
and (s, a >= i) -> (e, b >= i) will only pass through (m, x >= k).
WLOG assume i <= j (the other case is very similar).
We process the pairs of (i, j) in decreasing j-i.
We naively compute (s, 1) -> (e, c) by trying all (m, k). Call the optimum k, k1.
Now, (1, c-1) will only use [1, k1], (2, c) will only use [k1, c]. Call their optimum k, k2 and k3.
(1, c-2) will only use [1, k2], (2, c-1) will only use [k2, k3], (3, c) will only use [k3, c].
.....
To prove complexity, note that there are C values of j-i.
The sum of [1, k1], [k1, k2], etc that we loop through at each j-i sums to C.
Therefore each merge is O(C^2).

Final optimisation: Naive seg will MLE. Make the leaf nodes size 20 instead of 2.
					Use some dp to compute v[i][j] of the leaf nodes.
					In this way, we use more runtime but conserve memory.
*/


ll r, c, H[5005][205], V[5005][205];
// H is right, V is down

struct node {
	ll s, e, m, v[205][205];
	node *l, *r;
	node(ll S, ll E) {
		s = S, e = E, m = (s+e)/2;
		if (e-s+1 <= 20ll) leaf();
		else {
			l = new node(s, m);
			r = new node(m+1, e);
			merge();
		}
	}
	void leaf() {
		FOR(i, 1, c) v[i][i] = 0;
		FOR(i, 1, c) FOR(j, i+1, c) v[i][j] = v[i][j-1] + H[s][j-1];
		FOR(i, 1, c) DEC(j, i-1, 1) v[i][j] = v[i][j+1] + H[s][j];
		// here, v[i][j] = dist to go from (s, i) to (s, j)
		FOR(row, s+1, e) {
			FOR(i, 1, c) FOR(j, 1, c) v[i][j] += V[row-1][j];
			FOR(i, 1, c) FOR(j, 2, c) v[i][j] = min(v[i][j], v[i][j-1] + H[row][j-1]); // (s, i) -> (row, j-1) -> (row, j)
			FOR(i, 1, c) DEC(j, c-1, 1) v[i][j] = min(v[i][j], v[i][j+1] + H[row][j]); // (s, i) -> (row, j+1) -> (row, j)
			// here, v[i][j] = dist to go from (s, i) to (row, j)
		}
	}
	void merge() {
		// i <= j
		vi points = {1, c};
		DEC(diff, c-1, 0) {
			vi newpoints = {1};
			FOR(i, 1, c-diff) {
				ll j = i + diff;
				pi best = pi(LLINF, 0);
				FOR(k, points[i-1], points[i]) best = min(best, pi(l->v[i][k] + V[m][k] + r->v[k][j], k));
				v[i][j] = best.f;
				newpoints.pb(best.s);
			}
			newpoints.pb(c);
			points = newpoints;
		}
		
		// i >= j
		points = {1, c};
		DEC(diff, c-1, 0) {
			vi newpoints = {1};
			FOR(i, diff+1, c) {
				ll j = i - diff;
				pi best = pi(LLINF, 0);
				FOR(k, points[i-diff-1], points[i-diff]) best = min(best, pi(l->v[i][k] + V[m][k] + r->v[k][j], k));
				v[i][j] = best.f;
				newpoints.pb(best.s);
			}
			newpoints.pb(c);
			points = newpoints;
		}
	}
	void up(ll x) {
		if (e-s+1 <= 20ll) return leaf();
		else (x <= m ? l : r)->up(x);
		merge();
	}
} *seg;

void init(int R, int C, int h[5000][200], int v[5000][200]) {
	r = R, c = C;
	FOR(i, 1, r) FOR(j, 1, c-1) H[i][j] = h[i-1][j-1];
	FOR(i, 1, r-1) FOR(j, 1, c) V[i][j] = v[i-1][j-1];
	seg = new node(1, r);
}

void changeH(int P, int Q, int W) {
	H[P+1][Q+1] = W;
	seg->up(P+1);
}

void changeV(int P, int Q, int W) {
	V[P+1][Q+1] = W;
	seg->up(P+1);
}

int escape(int V1, int V2) {
	return seg->v[V1+1][V2+1];
}
