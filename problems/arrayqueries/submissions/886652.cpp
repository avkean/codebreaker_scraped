#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    cin >> N >> Q;
    priority_queue<int> pq;
    for (int i = 0; i < N; i++) {
        int x;
        cin >> x;
        pq.push(x);
    }
    while (Q--) {
        int A;
        cin >> A;
        cout << pq.top() << '\n';
        pq.pop();
        pq.push(A);
    }
}