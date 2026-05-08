#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll mergeCount(vector<int>& A, int l, int r) {
    if (r - l <= 1) return 0;
    int m = (l + r) / 2;
    ll cnt = mergeCount(A, l, m) + mergeCount(A, m, r);
    vector<int> tmp;
    int i = l, j = m;
    while (i < m && j < r) {
        if (A[i] <= A[j]) {
            tmp.push_back(A[i++]);
        } else {
            cnt += m - i; // all remaining left elements > A[j]
            tmp.push_back(A[j++]);
        }
    }
    while (i < m) tmp.push_back(A[i++]);
    while (j < r) tmp.push_back(A[j++]);
    for (int k = l; k < r; k++) A[k] = tmp[k - l];
    return cnt;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        vector<int> A(N);
        for (int i = 0; i < N; i++) cin >> A[i];
        cout << mergeCount(A, 0, N) << "\n";
    }
}