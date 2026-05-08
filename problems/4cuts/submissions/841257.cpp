#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<long long> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];

    // prefix sums
    vector<long long> pref(N+1, 0);
    for (int i = 0; i < N; i++) pref[i+1] = pref[i] + A[i];

    long long ans = LLONG_MAX;

    // middle cut: j = end of C (start of D is j+1)
    for (int j = 2; j <= N-2; j++) {
        // left part: 0..j-1 -> split into B and C
        int l = 1, r = j-1;
        long long best_left = LLONG_MAX;
        long long leftB, leftC;

        // find cut i in 1..j-1 that balances B and C
        while (l <= r) {
            int m = (l+r)/2;
            long long sumB = pref[m] - pref[0];
            long long sumC = pref[j] - pref[m];
            if (sumB < sumC) l = m+1;
            else r = m-1;
        }
        // check positions l-1, l
        for (int m : {l-1, l}) {
            if (m <= 0 || m >= j) continue;
            long long sumB = pref[m] - pref[0];
            long long sumC = pref[j] - pref[m];
            if (abs(sumB - sumC) < best_left) {
                best_left = abs(sumB - sumC);
                leftB = sumB; leftC = sumC;
            }
        }

        // right part: j..N-1 -> split into D and E
        l = j+1; r = N-1;
        long long best_right = LLONG_MAX;
        long long rightD, rightE;

        while (l <= r) {
            int m = (l+r)/2;
            long long sumD = pref[m] - pref[j];
            long long sumE = pref[N] - pref[m];
            if (sumD < sumE) l = m+1;
            else r = m-1;
        }
        for (int m : {l-1,l}) {
            if (m <= j || m >= N) continue;
            long long sumD = pref[m] - pref[j];
            long long sumE = pref[N] - pref[m];
            if (abs(sumD - sumE) < best_right) {
                best_right = abs(sumD - sumE);
                rightD = sumD; rightE = sumE;
            }
        }

        long long mx = max({leftB,leftC,rightD,rightE});
        long long mn = min({leftB,leftC,rightD,rightE});
        ans = min(ans, mx-mn);
    }

    cout << ans << "\n";
}