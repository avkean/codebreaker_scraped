#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    int M;
    cin >> N >> M;

    vector<int> A(N);
    for (int i = 0; i < N; i++) {
        cin >> A[i];
    }

    int B;
    cin >> B;

    set<int> positions;

    for (int x : A) {
        int cw = (x + B) % M;
        int ccw = (x - B) % M;
        if (ccw < 0) ccw += M;

        positions.insert(cw);
        positions.insert(ccw);
    }

    cout << positions.size() << "\n";
}