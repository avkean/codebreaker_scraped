#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll amountEaten(int N) {
    const int MAXN = 20000000;
    vector<bool> isPrime(MAXN + 1, true);

    isPrime[0] = isPrime[1] = false;

    for (int i = 2; i * i <= MAXN; i++) {
        if (isPrime[i]) {
            for (int j = i * i; j <= MAXN; j += i) {
                isPrime[j] = false;
            }
        }
    }

    ll sum = 0;
    int count = 0;

    for (int i = 2; i <= MAXN; i++) {
        if (isPrime[i]) {
            sum += i;
            count++;
            if (count == N) break;
        }
    }

    return sum;
}