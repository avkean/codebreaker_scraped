#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main() {
    int N, M, O = 0, E = 0;
    cin >> N >> M;
    for (int i=0;i<N;i++) {
        int C = 0;
        string S;
        cin >> S;
        for (auto x : S) {
            if (x=='1') {
                C+=1;
            }
        }
        if (C%2==0) E+=1;
        else O+=1;
    }
    cout << E*O;
    return 0;
}