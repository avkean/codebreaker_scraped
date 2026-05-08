#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int N, K; cin >> N >> K;
	if (K == 0) {
	    cout << 0 << endl;
    	return 0;
	}
    vector<int> A(N);
    for (int i = 0; i < N; i++) {
        cin >> A[i];
    }
    int maxA = *max_element(A.begin(), A.end());
    if (maxA < K) {
        cout << -1 << endl;
        return 0;
    }
    int safe_total = 0;
    for (int a: A) {
        safe_total += min(a, K - 1);
    }
    cout << safe_total + 1 << endl;
    return 0;
}