#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    long double I, X, K;
    int N;
    cin >> I >> N >> X >> K;

    long double totalTime = 0.0;

    for (int i = 0; i < N; i++) {
        long double D, S, W;
        cin >> D >> S >> W;
        totalTime += W + (D / S);
    }

    totalTime += (X / K);

    long double result = I - totalTime;

    cout << static_cast<long long>(round(result)) << "\n";

    return 0;
}
