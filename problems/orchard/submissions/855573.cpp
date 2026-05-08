#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    
    int n, m;
    cin >> n >> m;
    
    int total_ones = 0;
    vector<vector<int>> arr(n, vector<int>(m));
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            char s;
            cin >> s;
            arr[i][j] = (s == '1') ? 1 : -1;
            if (s == '1') total_ones++;
        }
    }
    
    int max_sum = 0;
    
    for (int top = 0; top < n; top++) {
        vector<int> col_sum(m, 0);
        
        for (int bottom = top; bottom < n; bottom++) {
            for (int j = 0; j < m; j++) {
                col_sum[j] += arr[bottom][j];
            }
            
            int current = 0;
            for (int j = 0; j < m; j++) {
                current = max(0, current + col_sum[j]);
                max_sum = max(max_sum, current);
            }
        }
    }
    
    cout << total_ones - max_sum;
}