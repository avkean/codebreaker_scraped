#include "mosaic.h"
#include <bits//stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
typedef tree<long long, null_type, less<long long>, rb_tree_tag,
             tree_order_statistics_node_update>
    ordered_set;
typedef tree<long long, null_type, less_equal<long long>, rb_tree_tag,
             tree_order_statistics_node_update>
    ordered_multiset;
#define ll long long
#define iloop(m, h) for (auto i = m; i != h; i += (m < h ? 1 : -1))
#define jloop(m, h) for (auto j = m; j != h; j += (m < h ? 1 : -1))
#define kloop(m, h) for (auto k = m; k != h; k += (m < h ? 1 : -1))
#define pll pair<ll, ll>
#define INF 1000000000000000
#define MOD1 1000000007
#define MOD2 998244353
#define MOD3 1000000009

vector<long long> mosaic(vector<int> X, vector<int> Y, vector<int> T, vector<int> B, vector<int> L, vector<int> R) {
	vector<ll> ans;
	ll n = X.size(), q = T.size();
	int rv[3][n];
	iloop(0, n) rv[0][i] = X[i];
	if (n > 1) rv[1][0] = Y[1];
	if (n > 2) rv[2][0] = Y[2];
	iloop(1, 3) jloop(1, n) rv[i][j] = (rv[i-1][j] == 0 && rv[i][j-1] == 0);
	ll r[3][n+1];
	r[0][0] = r[1][0] = r[2][0] = 0;
	iloop(0, 3) jloop(0, n) r[i][j+1] = r[i][j] + rv[i][j];
	int cv[3][n];
	iloop(0, n) cv[0][i] = Y[i];
	if (n > 1) cv[1][0] = X[1];
	if (n > 2) cv[2][0] = X[2];
	iloop(1, 3) jloop(1, n) cv[i][j] = (cv[i-1][j] == 0 && cv[i][j-1] == 0);
	ll c[3][n+1];
	c[0][0] = c[1][0] = c[2][0] = 0;
	iloop(0, 3) jloop(0, n) c[i][j+1] = c[i][j] + cv[i][j];
	ans.assign(q, 0);
	iloop(0, q) {
		if (T[i] <= 2) jloop(T[i], min(B[i]+1, 3)) ans[i] += r[j][R[i]+1] - r[j][L[i]];
		if (L[i] <= 2) jloop(L[i], min(R[i]+1, 3)) ans[i] += c[j][B[i]+1] - c[j][T[i]];
		if (T[i] <= 2 && L[i] <= 2) jloop(T[i], min(B[i]+1, 3)) kloop(L[i], min(R[i]+1, 3)) ans[i] -= rv[j][k];
	}
	if (n <= 3) return ans;
	ll sr[n-1], sc[n-1], csr = 0, csc = 0;
	sr[0] = sc[0] = 0;
	iloop(2, n) {
		csr += rv[2][i], csc += cv[2][i];
		sr[i-1] = sr[i-2] + csr, sc[i-1] = sc[i-2] + csc;
	}
	iloop(0, q) if (B[i] >= 3 && R[i] >= 3) {
		if (B[i] >= R[i]) {
			ans[i] += sr[R[i] - 2];
			ans[i] += sc[B[i] - 2];
			ans[i] -= sc[B[i] - R[i]];
			ans[i] -= (R[i] - 2) * rv[2][2];
		}
		else {
			ans[i] += sc[B[i] - 2];
			ans[i] += sr[R[i] - 2];
			ans[i] -= sr[R[i] - B[i]];
			ans[i] -= (B[i] - 2) * rv[2][2];
		}
		if (T[i] > 3) {
			T[i]--;
			swap(T[i], B[i]);
			if (B[i] >= R[i]) {
				ans[i] -= sr[R[i] - 2];
				ans[i] -= sc[B[i] - 2];
				ans[i] += sc[B[i] - R[i]];
				ans[i] += (R[i] - 2) * rv[2][2];
			}
			else {
				ans[i] -= sc[B[i] - 2];
				ans[i] -= sr[R[i] - 2];
				ans[i] += sr[R[i] - B[i]];
				ans[i] += (B[i] - 2) * rv[2][2];
			}
			swap(B[i], T[i]);
			T[i]++;
		}
		if (L[i] > 3) {
			L[i]--;
			swap(L[i], R[i]);
			if (B[i] >= R[i]) {
				ans[i] -= sr[R[i] - 2];
				ans[i] -= sc[B[i] - 2];
				ans[i] += sc[B[i] - R[i]];
				ans[i] += (R[i] - 2) * rv[2][2];
			}
			else {
				ans[i] -= sc[B[i] - 2];
				ans[i] -= sr[R[i] - 2];
				ans[i] += sr[R[i] - B[i]];
				ans[i] += (B[i] - 2) * rv[2][2];
			}
			swap(L[i], R[i]);
			L[i]++;
		}
		if (T[i] > 3 && L[i] > 3) {
			T[i]--, L[i]--;
			swap(T[i], B[i]);
			swap(L[i], R[i]);
			if (B[i] >= R[i]) {
				ans[i] += sr[R[i] - 2];
				ans[i] += sc[B[i] - 2];
				ans[i] -= sc[B[i] - R[i]];
				ans[i] -= (R[i] - 2) * rv[2][2];
			}
			else {
				ans[i] += sc[B[i] - 2];
				ans[i] += sr[R[i] - 2];
				ans[i] -= sr[R[i] - B[i]];
				ans[i] -= (B[i] - 2) * rv[2][2];
			}
		}
	}
	return ans;
}
