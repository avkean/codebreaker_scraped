#include <bits/stdc++.h>
#include "secret.h"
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
#define ti tuple<ll,ll,ll,ll>
#define vi vector<int>
#define ff first 
#define ss second
#define rep(i,a,b) for(ll i=(a); i<(b); i++)
#define repd(i,a,b) for(ll i=(a)-1; i!=(b)-1; i--)
#define all(x) x.begin(),x.end()
#define sz(a) ((int) (a).size())
#define me(a, x) memset(a, x, sizeof(a))
#define nl '\n'
#define cma <<','<<
ll mod = 1e9 + 7;
ll inf = 1e18;
const int maxn = 5e5+5;
const ll lg = 20;
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
inline ld gen_random(ld l, ld r) {
    return uniform_real_distribution<ld>(l, r)(rng);
}

int n;
vector<int> a;
vector<vector<int>> st;

void Init(int N, int A[]) {
	int n = N;
	a.assign(A, A + N);

	int lg = (n <= 1) ? 0 : (32 - __builtin_clz(n - 1));
	st.assign(lg, vector<int>(n, 0));

	rep(k, 0, lg) {
		int h = 1 << k;
		int b = 1 << (k + 1);

		for (int s = 0; s < n; s += b) {
			int mid = min(s + h, n);
			int end = min(s + b, n);

			if (mid - 1 >= s) {
				st[k][mid - 1] = a[mid - 1];
				for (int i = mid - 2; i >= s; i--) {
					st[k][i] = Secret(a[i], st[k][i + 1]);
				}
			}

			if (mid < end) {
				st[k][mid] = a[mid];
				for (int i = mid + 1; i < end; i++) {
					st[k][i] = Secret(st[k][i - 1], a[i]);
				}
			}
		}
	}
}

int Query(int L, int R) {
	if (L == R) return a[L];
	int k = 31 - __builtin_clz(L ^ R);
	return Secret(st[k][L], st[k][R]);
}
