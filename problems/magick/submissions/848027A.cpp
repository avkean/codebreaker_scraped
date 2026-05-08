#include <bits/stdc++.h>
using namespace std;

int cover(int N, int K, string S) {
    vector<int> vect(K, 0);
    for (int i = 0; i < N; i++) {
        vect[i % K] = (vect[i % K] + (S[i] - '0')) % 10;
    }
    int res = 0;
    for (int i = 0; i < K; i++) {
        res = res * 10 + vect[i];
    }
    return res + 1;
}