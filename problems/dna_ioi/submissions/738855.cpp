#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef deque<int> dqi;
typedef pair<ll, ll> pll;

#define ppf pop_front
#define pf push_front
#define pb push_back
#define fr first
#define sc second
#define all(a) a.begin(), a.end()
#define sr(a) sort(all(a))
#define sz(a) a.size()
#define rep(x, a, b) for(auto x=a;(a<b?x<b:x>b);(a<b?x++:x--))
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)

const int MAXN = 1e5+5;

string A, B;
int n;
int prefMismatch[MAXN][3][3];

int charIdx(char c) {
	if (c == 'A') return 0;
	if (c == 'T') return 1;
	return 2;
}

void init(string a, string b) {
	A = a, B = b, n = sz(a);
	memset(prefMismatch, 0, sizeof(prefMismatch));
	int ai = charIdx(A[0]);
	int bi = charIdx(B[0]);
	prefMismatch[0][ai][bi] = 1;
	rep(i, 1, n) {
		ai = charIdx(A[i]);
		bi = charIdx(B[i]);
		rep(x, 0, 3) rep(y, 0, 3) {
			prefMismatch[i][x][y] = prefMismatch[i-1][x][y];
		}
		prefMismatch[i][ai][bi]++;
	}
}

int get_distance(int x, int y) {
	int mismatch[3][3] = {};
	int cntA[3] = {}, cntB[3] = {};
	rep(i, 0, 3) rep(j, 0, 3) {
		mismatch[i][j] = prefMismatch[y][i][j] - (x ? prefMismatch[x-1][i][j] : 0);
		cntA[i] += mismatch[i][j];
		cntB[j] += mismatch[i][j];
	}
	rep(i, 0, 3) if (cntA[i] != cntB[i]) return -1;
	int swaps = 0;
	rep(i, 0, 3) rep(j, i+1, 3) {
		int d = min(mismatch[i][j], mismatch[j][i]);
		swaps += d;
		mismatch[i][j] -= d;
		mismatch[j][i] -= d;
	}
	int rem = 0;
	rep(i, 0, 3) rep(j, 0, 3) {
		if (i != j) rem += mismatch[i][j];
	}
	swaps += ((rem/3)<<1);
	return swaps;
}