#include <bits/stdc++.h>
#include "kangaroohunt.h"
using namespace std;

void kangaroo(int N, int Q) {
    int cur = confuse(1, 1);  // current state of kangaroo 1 after toggle

    for (int i = 1; i < N; i++) {
        if (cur == 0) {
            // Flip i and i+1. Then i becomes 1.
            // Returned count = 1 + (new state of i+1).
            int ret = confuse(i, i + 1);
            cur = ret - 1;
        } else {
            // Keep i as 1, only flip i+1.
            // Returned count = new state of i+1.
            int ret = confuse(i + 1, i + 1);
            cur = ret;
        }
    }

    if (cur == 0) {
        confuse(N, N);
    }
}