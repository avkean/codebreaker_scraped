#include <bits/stdc++.h>
#include <cstdio>
#include <algorithm>

using namespace std;

// Global array to stay within 32MB limit. 
// 1,000,001 ints = ~4MB.
int counts[1000005];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    int current_k = 0;

    for (int i = 0; i < n; ++i) {
        int type, x;
        scanf("%d %d", &type, &x);

        // If x > n, it can't possibly contribute to a 1...K collection
        // where K could reach x, because we don't have enough moves.
        if (type == 1) { // Buy
            if (x <= n) {
                counts[x]++;
                // If we just bought the candy needed for the next K
                while (current_k + 1 <= n && counts[current_k + 1] > 0) {
                    current_k++;
                }
            }
        } else { // Eat
            if (x <= n && counts[x] > 0) {
                counts[x]--;
                // If we ate the last of a candy type within our current K
                if (counts[x] == 0 && x <= current_k) {
                    current_k = x - 1;
                }
            }
        }
        printf("%d\n", current_k);
    }

    return 0;
}
