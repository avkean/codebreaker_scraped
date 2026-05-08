#include <bits/stdc++.h> 
using namespace std;

template <class T>
inline bool mnto(T& a, T b) {return a > b ? a = b, 1 : 0;}
template <class T>
inline bool mxto(T& a, T b) {return a < b ? a = b, 1: 0;}
#define REP(i, s, e) for (int i = s; i < e; i++)
#define RREP(i, s, e) for (int i = s; i >= e; i--)
typedef long long ll;
typedef long double ld;
#define MP make_pair
#define FI first
#define SE second
typedef pair<int, int> ii;
typedef pair<ll, ll> pll;
#define MT make_tuple
typedef tuple<int, int, int> iii;
#define ALL(_a) _a.begin(), _a.end()
#define pb push_back
typedef vector<int> vi;
typedef vector<ll> vll;
typedef vector<ii> vii;

#ifdef DEBUG
#define debug(args...) printf(args)
#else
#define debug(args...)
#endif

#define INF 1000000005
#define LINF 1000000000000000005
#define MOD 1000000007
#define MAXN 1000005

/*
map<vi, int> memo;

int dp(vi a) {
	if (memo.find(a) != memo.end()) return memo[a];
	vi v;
	REP (i, 0, a.size()) {
		REP (j, 1, a[i] + 1) {
			a[i] -= j;
			if (i + 1 < a.size()) a[i + 1] += j;
			v.pb(dp(a));
			a[i] += j;
			if (i + 1 < a.size()) a[i + 1] -= j;
		}
	}
	sort(ALL(v));
	v.resize(distance(v.begin(), unique(ALL(v))));
	int res = v.size();
	REP (i, 0, v.size()) {
		if (v[i] != i) {
			res = i;
			break;
		}
	}
	if (res == 0) {
	REP (i, 0, a.size()) {
		printf("%d ", a[i]);
	}
	printf(": %d\n", res);
	}
	return memo[a] = res;
}
*/

int n;
int a[MAXN];

int main() {
	scanf("%d", &n);
	REP (i, 0, n) {
		scanf("%d", &a[i]);
	}
	int x = 0;
	for (int i = n % 2; i < n; i += 2) {
		x ^= a[i];
	}
	if (x == 0) {
		printf("Oolimry\n");
	} else {
		printf("Errorgorn\n");
	}
	return 0;
}
