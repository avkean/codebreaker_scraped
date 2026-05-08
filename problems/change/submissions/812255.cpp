#include <bits/stdc++.h>
using namespace std;

int main() {
    long long c5, c10, c20, c50, v;
    cin >> c5 >> c10 >> c20 >> c50 >> v;

    long long best = LLONG_MAX;
    long long b5=0, b10=0, b20=0, b50=0;

    long long max50 = min(c50, v / 50);

    for (long long u50 = max(0LL, max50 - 2000); u50 <= max50; u50++) {
        long long r1 = v - u50 * 50;
        if (r1 < 0) continue;

        long long max20 = min(c20, r1 / 20);
        for (long long u20 = max(0LL, max20 - 2000); u20 <= max20; u20++) {
            long long r2 = r1 - u20 * 20;
            if (r2 < 0) continue;

            long long u10 = min(c10, r2 / 10);
            r2 -= u10 * 10;

            long long u5 = min(c5, r2 / 5);
            r2 -= u5 * 5;

            if (r2 == 0) {
                long long total = u50 + u20 + u10 + u5;
                if (total < best) {
                    best = total;
                    b5 = u5;
                    b10 = u10;
                    b20 = u20;
                    b50 = u50;
                }
            }
        }
    }

    if (best == LLONG_MAX) {
        cout << -1;
    } else {
        cout << b5 << " " << b10 << " " << b20 << " " << b50 << " " << best;
    }
}
