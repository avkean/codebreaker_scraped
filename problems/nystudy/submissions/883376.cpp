#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q; cin >> N >> Q;
    int checked[N + 1];
    vector <int> stack; int output[N];
    stack.push_back(0);
    checked[0] = 0;
    int r;
    for (int i = 1; i <= N + Q; i++) {
        cin >> r;
        stack.push_back(r);
        if (i <= N) {
            checked[i] = 0;
        }
    }
    for (int i = 1; i <= N; i++) {
        int x = stack.back();
        if (checked[x] == 0) {
            checked[x] = i;
            output[N - i] = x;
        } else {
            i--;
        }
        stack.pop_back();
    }
    for (int i = 0; i < N; i++) {
        cout << output[i];
        if (i < N - 1) {
            cout << " ";
        }
    }
}