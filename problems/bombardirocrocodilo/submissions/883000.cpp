#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    string a, b, c; cin >> a >> b >> c;

    if ((a.back() - '0') % 2 == 1) {
        cout << 1;
    } else if ((b.back() - '0') % 2 == 1) {
        cout << 2;
    } else {
        cout << 3;
    }

    return 0;
}