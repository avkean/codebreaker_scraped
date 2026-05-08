#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

long long delivery(int N, int K, int L, int positions[]) {
    vector<long long> A, B;
    for (int i = 0; i < N; ++i) {
        int p = positions[i];
        if (p == 0) continue;
        if (2LL * p <= L) {
            A.push_back(p);
        } else {
            B.push_back(L - p);
        }
    }

    sort(A.rbegin(), A.rend());
    sort(B.rbegin(), B.rend());

    int nA = A.size();
    int nB = B.size();

    vector<long long> dpA(nA + 1, 0), dpB(nB + 1, 0);
    for (int i = nA - 1; i >= 0; --i) {
        if (i + K < nA) {
            dpA[i] = 2 * A[i] + dpA[i + K];
        } else {
            dpA[i] = 2 * A[i];
        }
    }
    for (int i = nB - 1; i >= 0; --i) {
        if (i + K < nB) {
            dpB[i] = 2 * B[i] + dpB[i + K];
        } else {
            dpB[i] = 2 * B[i];
        }
    }

    long long ans = dpA[0] + dpB[0];
    for (int x = 0; x <= min(K, nA); ++x) {
        int y = min(K - x, nB);
        long long cur = L + dpA[x] + dpB[y];
        if (cur < ans) ans = cur;
    }

    return ans;
}