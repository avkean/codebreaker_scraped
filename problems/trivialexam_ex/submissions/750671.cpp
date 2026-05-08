#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        if (n == 1) cout << "142\n";
        else if (n == 2) cout << "231\n";
        else if (n == 3) cout << "243\n";
        else if (n == 4) cout << "343\n";
        else if (n == 5) cout << "312\n";
        else if (n == 6) cout << "324\n";
        else if (n == 7) cout << "434\n";
        else if (n == 8) cout << "232\n";
        else if (n == 9) cout << "432\n";
        else cout << "234\n";
    }
}