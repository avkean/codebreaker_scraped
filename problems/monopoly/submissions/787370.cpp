#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;

int m[400005];

int ways (int num) {
    if (num == 1) {
        return 1;
    } else if (num < 0) {
        return 0;
    } else if (num == 0) {
        return 1;
    }

    int ans = 0;

    if (m[num] == -1) {
        m[num] = 0;
        for (int i = 1; i <= 6; i++) {
            m[num] = (m[num] + ways(num-i)) % MOD;
        }
    }

    return m[num] % MOD;
}

int main() {
    int TC;
    cin >> TC;
    
    for (int i = 0; i < 400005; i++) {
      m[i] = -1;
    }

    for (int i = 0; i < TC; i++) {
        int N, X;
        char S;

        cin >> N >> S >> X;
        int side = S - 65;

        int index = side * (N-1) + X;

        if (index == (N - 1) * 4) {
            index = 0;
        }
        
        cout << ways(index) << endl; 
    }
}
