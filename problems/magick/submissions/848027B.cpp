#include <bits/stdc++.h>
using namespace std;

string guess(int N, int K, string S) {
    vector<int> vect(K, 0), temp(K);
    int id = -1;
    
    for (int i = 0; i < N; i++) {
        if (S[i] == '?' && id == -1) id = i;
        else if (S[i] != '?') vect[i % K] = (vect[i % K] + (S[i] - '0')) % 10;
    }
    
    int a = id % K;  
    int code = id;    
    for (int i = K - 1; i >= 0; i--) {
        temp[i] = (code - vect[i] + 10) % 10;
        code /= 10;
    }
    
    string ans = "";
    for (int i = 0; i < K; i++) ans += char('0' + temp[(i + a) % K]);
    return ans;
}