#include <bits/stdc++.h>

using namespace std;
int query(int x);

vector<int> dp, first_index;

int q(int n, int x){
    if (x >= n) return 11;
    if (dp[x] != -1) return dp[x];
    return dp[x] = query(x);
}

vector<int> findA(int n, int m){
    dp.assign(n, -1);
    first_index.assign(m + 2, 0);
    vector<int> a;

    dp[0] = 1;
    dp[n - 1] = m;
    first_index[m + 1] = n;
    for (int i = 2; i <= m; i++){
        int largest_index = 0;
        for (int j = 8; j >= 0; j--){
            if (q(n, largest_index + (1 << j)) < i) largest_index += 1 << j;
        }
        first_index[i] += largest_index + 1;
    }
    for (int i = 1; i <= m; i++){
        for (int j = first_index[i]; j < first_index[i + 1]; j++) a.push_back(i);
    }
    return a;
}