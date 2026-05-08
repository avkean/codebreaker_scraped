#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n, m;
    cin >> n >> m;
    
    vector<vector<long long>> A(n, vector<long long>(m));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> A[i][j];
    
    vector<vector<long long>> up(n, vector<long long>(m));
    vector<vector<long long>> down(n, vector<long long>(m));
    vector<vector<long long>> left_(n, vector<long long>(m));
    vector<vector<long long>> right_(n, vector<long long>(m));
    
    for (int j = 0; j < m; j++) {
        up[0][j] = A[0][j];
        for (int i = 1; i < n; i++)
            up[i][j] = max(A[i][j], up[i-1][j] + A[i][j]);
    }
    
    for (int j = 0; j < m; j++) {
        down[n-1][j] = A[n-1][j];
        for (int i = n-2; i >= 0; i--)
            down[i][j] = max(A[i][j], down[i+1][j] + A[i][j]);
    }
    
    for (int i = 0; i < n; i++) {
        left_[i][0] = A[i][0];
        for (int j = 1; j < m; j++)
            left_[i][j] = max(A[i][j], left_[i][j-1] + A[i][j]);
    }
    
    for (int i = 0; i < n; i++) {
        right_[i][m-1] = A[i][m-1];
        for (int j = m-2; j >= 0; j--)
            right_[i][j] = max(A[i][j], right_[i][j+1] + A[i][j]);
    }
    
    long long ans = LLONG_MIN;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            long long vert = max(up[i][j], down[i][j]);
            long long horiz = max(left_[i][j], right_[i][j]);
            long long v = vert + horiz - A[i][j];
            ans = max(ans, v);
        }
    }
    
    cout << ans << "\n";
    return 0;
}