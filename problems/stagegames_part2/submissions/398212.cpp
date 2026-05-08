#include <bits/stdc++.h>

#include "stagegames_part2.h"
using namespace std;

void play2(int N) {
        int a[N];
        for (int i = 0; i < N; i++) a[i] = 0;
        int ask[N];
        int p = -1;
        for (int i = 1; i < N; i++) {
                if (i < 2) {
                        ask[0] = 1, ask[i] = N;
                        int cur = 2;
                        for (int j = 1; j < N; j++) {
                                if (j != i) ask[j] = cur++;
                        }
                        int x = ask2(ask);
                        swap(ask[0], ask[i]);
                        int y = ask2(ask);
                        // x - y = (N - a[i] + a[0] - 1) - (N - a[0] + a[i] - 1)
                        // x - y = a[0] - a[i] << 1
                        a[i] = a[0] - (x - y >> 1);
                        p = a[0] > a[i] ? 0 : i;
                } else {
                        int cur = 3;
                        for (int j = 0; j < N; j++) {
                                if (j != p && j != i && j != i + 1) ask[j] = cur++;
                        }
                        ask[p] = 2, ask[i] = 1, ask[i + 1] = N;
                        int x = ask2(ask);  // x = a[p] - 2 + a[i] - 1 + N - a[i + 1]
                        swap(ask[i], ask[i + 1]);
                        int y = ask2(ask);  // y = a[p] - 2 + N - a[i] + a[i + 1] - 1
                        // x - y = a[i] - a[i + 1] << 1
                        if (x - y < 0) {  // a[i] < a[i + 1]
                                ask[i] = 1, ask[p] = N, ask[i + 1] = 2;
                                int z = ask2(ask);  // z = a[i] - 1 + N - a[p] + a[i + 1] - 2
                                // z - x = a[i] - 1 + N - a[p] + a[i + 1] - 2 - a[p] + 2 - a[i] + 1 - N + a[i + 1]
                                // z - x = - a[p] - a[p] + a[i + 1] + a[i + 1]
                                a[i + 1] = a[p] + (z - x >> 1);
                                a[i] = a[i + 1] - (y - x >> 1);
                        } else if (x - y > 0) {  // a[i] > a[i + 1]
                                ask[i + 1] = 1, ask[p] = N, ask[i] = 2;
                                int z = ask2(ask);  // z = a[i + 1] - 1 + N - a[p] + a[i] - 2
                                // z - y = a[i + 1] - 1 + N - a[p] + a[i] - 2 - a[p] + 2 - N + a[i] - a[i + 1] + 1
                                // z - y = - a[p] - a[p] + a[i] + a[i]
                                a[i] = a[p] + (z - y >> 1);
                                a[i + 1] = a[i] - (x - y >> 1);
                        } else {
                                assert(0);
                        }
                        i++;
                }
        }
        int offset = *min_element(a, a + N);
        for (int i = 0; i < N; i++) a[i] -= offset - 1;
        answer(a);
}