#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<int> H(N);
    for (int i = 0; i < N; i++) {
        cin >> H[i];
    }

    vector<int> positions(N, 0);
    stack<int> stack;

    for (int i = 0; i < N; i++) {
        while (!stack.empty() and H[stack.top()] < H[i]) {
            positions[stack.top()] = i + 1;
            stack.pop();
        }
        stack.push(i);
    }

    for (auto position: positions) {
        cout << position << " ";
    }

    return 0;
}