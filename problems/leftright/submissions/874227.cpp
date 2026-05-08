#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    deque<int> A, B;
    // Invariant (only enforced before swaps): 
    // logical array = A + B, |A| = ceil(n/2) during swap

    while (q--) {
        int t; cin >> t;
        if (t == 1) {
            int x; cin >> x;
            B.push_back(x);
        } else {
            int n = A.size() + B.size();
            if (n == 0) continue;
            int target = (n + 1) / 2;
            // rebalance: A should have `target` elements
            while ((int)A.size() < target) { A.push_back(B.front()); B.pop_front(); }
            while ((int)A.size() > target) { B.push_front(A.back()); A.pop_back(); }
            swap(A, B); // swap halves
        }
    }

    for (int x : A) cout << x << ' ';
    for (int x : B) cout << x << ' ';
    cout << '\n';
}