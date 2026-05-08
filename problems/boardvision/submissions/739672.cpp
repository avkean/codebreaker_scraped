#include <bits/stdc++.h>
using namespace std;
//shit ri problems not worth my time
//this one is especially egregious
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    if (!(cin >> N)) return 0;
    
    // rows and cols indexed 1..N
    vector<bool> rows(N + 1, false), cols(N + 1, false);
    // diagonals: x-y in [-(N-1)..N-1] -> shift by (N-1) -> size = 2*N - 1
    // x+y in [2..2N] -> shift by -2 -> range [0..2N-2] -> size = 2*N - 1
    int D = 2 * N - 1;
    vector<bool> diag1(D, false), diag2(D, false);

    long long uniq_rows = 0, uniq_cols = 0, uniq_d1 = 0, uniq_d2 = 0;

    for (int i = 0; i < N; ++i) {
        int x, y;
        cin >> x >> y;
        if (!rows[y]) { rows[y] = true; ++uniq_rows; }
        if (!cols[x]) { cols[x] = true; ++uniq_cols; }
        int idx1 = (x - y) + (N - 1); // 0 .. 2N-2
        if (!diag1[idx1]) { diag1[idx1] = true; ++uniq_d1; }
        int idx2 = (x + y) - 2;      // 0 .. 2N-2
        if (!diag2[idx2]) { diag2[idx2] = true; ++uniq_d2; }
    }

    long long total = 4LL * N - (uniq_rows + uniq_cols + uniq_d1 + uniq_d2);
    cout << total << '\n';
    return 0;
}
