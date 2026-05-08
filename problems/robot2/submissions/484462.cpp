# include <bits/stdc++.h>
# define ll long long

using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int n, a = 0, b = 0, x, y;
    cin >> n;
    vector<pair<int, int>> arr(n + 1);
    arr[0] = {0, 0};
    char c;
    for (int i = 1; i <= n; i++) {
        cin >> c;
        switch (c) {
            case 'U': arr[i] = {a, ++b}; break;
            case 'D': arr[i] = {a, --b}; break;
            case 'L': arr[i] = {--a, b}; break;
            case 'R': arr[i] = {++a, b}; break;
        }
    }
    cin >> x >> y;
    if ((abs(x) + abs(y) > n) || ((abs(x) + abs(y)) % 2 != n % 2)) {
        cout << "-1\n";
        return 0;
    }
    int l = 0, r = n;
    while (l < r) {
        int m = (l + r) / 2;
        bool can = 0;
        for (int i = 0; i <= n - m; i++) {
            int x1 = arr[i].first, y1 = arr[i].second;
            int x2 = x - arr[n].first + arr[i + m].first, y2 = y - arr[n].second + arr[i + m].second;
            if ((abs(x1 - x2) + abs(y1 - y2) <= m) && ((abs(x1 - x2) + abs(y1 - y2)) % 2 == m % 2)) {
                can = 1;
                break;
            }
        }
        if (can)
            r = m;
        else
            l = m + 1;
    }
    cout << l << "\n";
    return 0;
}