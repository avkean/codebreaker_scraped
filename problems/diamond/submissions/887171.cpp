#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    int N = 0;
    cin >> N;
    for (int x = 1; x <= N; x++) {
        for (int j = x; j < N; j++) {
            cout << " ";
        }
        for (int i = 0; i < x * 2 - 1; i++) {
            cout << "*";
        }
        cout << endl;
    }
    for (int x = N - 1; x >= 1; x--) {
        for (int j = 0; j < N - x; j++) {
            cout << " ";
        }
        for (int i = 0; i < x * 2 - 1; i++) {
            cout << "*";
        }
        cout << endl;
    }
}