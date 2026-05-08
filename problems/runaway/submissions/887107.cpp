#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, Q; cin >> N >> M >> Q;
    vector <int> clones(M);
    for (int i = 0; i < M; i++) {
        cin >> clones[i];
    }
    sort(clones.begin(), clones.end());
    for (int i = 0; i < Q; i++) {
        int p; cin >> p;
        // ket moves in direction of more space
        // clones move towards ket
        // find the two restricting sides
        // if it is clone and clone, (clone2 - clone1 - 1) / 2, round up
        // if it is clone and wall, clone - wall
        // found by pattern recognition
        if (p < clones[0]) {
            cout << clones[0] - 1 << "\n";
        } else if (p > clones[M - 1]) {
            cout << N - clones[M - 1] << "\n";
        } else {
            auto upper = upper_bound(clones.begin(), clones.end(), p);
            auto lower = upper - 1;
            int distance = *upper - *lower - 1;
            if (distance % 2 == 0) {
                cout << distance / 2 << "\n";
            } else {
                cout << distance / 2 + 1 << "\n";
            }
        }
    }
    return 0;
}