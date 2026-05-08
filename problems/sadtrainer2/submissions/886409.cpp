#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q; cin >> N >> Q;
    vector <int> v(N);
    for (int i = 0; i < N; i++) {
        cin >> v[i];
    }
    sort(v.begin(), v.end());
    for (int i = 0; i < Q; i++) {
        int x; cin >> x;
        int min = 0; int max = N - 1;
        while (true) {
            int mid = (min + max) / 2;
            if (v[mid] == x) {
                cout << "Yes\n";
                break;
            } else if (v[mid] < x) {
                min = mid + 1;
            } else {
                max = mid - 1;
            }
            if (min > max) {
                cout << "No\n";
                break;
            }
        }
    }
    return 0;
}