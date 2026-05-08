#include <iostream>
#include <algorithm>
using namespace std;

int N;
int A[1005];
int DP[1005][1005]; // Max number of intersecting pairs

int F(int S, int E) {
    if (~ DP[S][E]) return DP[S][E];
    if (S > E) return 0; // No match
    DP[S][E] = 0;
    // If there is a match
    if (S != E) {
        DP[S][E] = max(DP[S][E], (A[E] == 0) + F(S, E - 1));
        DP[S][E] = max(DP[S][E], (A[S] == 0) + F(S + 1, E));
        if (A[S] == A[E]) DP[S][E] = max(DP[S][E], (A[S] == 0) + 1 + F(S + 1, E - 1));
    }
    // Try chaining
    for (int a = S + 1; a < E; ++a)
        if (A[S] == A[a])
            DP[S][E] = max(DP[S][E], 1 + F(S + 1, a - 1) + F(a, E));
    for (int a = S + 1; a < E; ++a)
        if (A[a] == A[E])
            DP[S][E] = max(DP[S][E], 1 + F(a + 1, E - 1) + F(S, a));
    return DP[S][E];
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> N;
    for (int a = 0; a < N; ++a)
        cin >> A[a];
    for (int a = 0; a < N; ++a)
        for (int b = 0; b < N; ++b)
            DP[a][b] = -1;
    cout << N - F(0, N - 1) << "\n";
    return 0;
}