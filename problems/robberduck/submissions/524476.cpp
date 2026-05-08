#include <bits/stdc++.h>
using namespace std;

#define int long long

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int N, X, T;
    cin >> N >> X >> T;
    vector<int> A(N), F;

    for (int i = 0; i < N; i++) cin >> A[i];

    F = A;
    vector<pair<int, int>> VD(T);
    for (int i = 0; i < T; i++) {
        cin >> VD[i].first >> VD[i].second;
        F[VD[i].first - 1] += VD[i].second;
    }

    for (int i = 1; i < N; i++) F[i] += F[i - 1];
    int Y = lower_bound(F.begin(), F.end(), X) - F.begin() + 1;
    
    if (Y == N + 1) {
        cout << "-1 -1";
        return 0;
    }

    for (int i = 0; i < Y; i++) X -= A[i];
    for (int i = 0; i < T; i++) {
        if (VD[i].first <= Y) X -= VD[i].second;
        if (X <= 0) {
            cout << Y << " " << ++i;
            return 0;
        }
    }
}