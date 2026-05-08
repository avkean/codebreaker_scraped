#include <bits/stdc++.h>
using namespace std;

long long a[100000];
#define int long long
const int INF = 2e15;
const int MAX_N = 2e5;// implement this
int dp_before[MAX_N], dp_cur[MAX_N];
int counts[100010];
int amount;
int cur_l=0;
int cur_r=-1;
long long f(int s, int e) {
    while (cur_l > s) {
        cur_l--;
        //add cur_l;
        amount += counts[a[cur_l]];
        counts[a[cur_l]]++;
	}
    while (cur_r < e) {
        cur_r++;
        amount += counts[a[cur_r]];
        counts[a[cur_r]]++;
  	}
    while (cur_l < s) {
        counts[a[cur_l]]--;
        amount -= counts[a[cur_l]];
        cur_l++;
    }
    while (cur_r > e) {
        counts[a[cur_r]]--;
        amount -= counts[a[cur_r]];
        cur_r--;
    }
    return amount;
}
// given dp_before, compute dp_cur[l], ... dp_cur[r] (inclusive)
void compute(int l, int r, int optl, int optr) {
    if (l > r) return;
    int mid = (l + r) >> 1;
    pair<int, int> best = {INF, -1};
    for (int k = optl; k <= min(mid, optr); k++) {
        best = min(best, {dp_before[k - 1] + f(k, mid), k});
    }
    dp_cur[mid] = best.first;
    int opt = best.second;
    compute(l, mid - 1, optl, opt);
    compute(mid + 1, r, opt, optr);
}



signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int n, k; cin >> n >> k;
    for (int i = 0; i < n; i++) cin >> a[i];
	for (int i = 0; i < n; i++) dp_before[i] = f(0, i);
	for (int i = 0; i < k-1; i++) {
		compute(0,n-1,0,n-1);
		for (int j = 0; j < n; j++) dp_before[j] = dp_cur[j];
	}
    cout << dp_before[n-1];
}