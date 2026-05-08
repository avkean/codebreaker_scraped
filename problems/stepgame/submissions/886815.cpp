#include <bits/stdc++.h>
using namespace std;

int main() {
    int a;
    cin >> a;

    vector<int> b(a);
    for (int i = 0; i < a; i++) {
        cin >> b[i];
    }

    int current = b[0];
    int best = b[0];

    for (int i = 1; i < a; i++) {
        current = min(b[i], current + b[i]); 
        best = min(best, current);
    }

    cout << best << endl;
}