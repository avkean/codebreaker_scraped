#include <bits/stdc++.h>
using namespace std;

vector<vector<char>> rotate90(const vector<vector<char>>& mat) {
    int n = mat.size();
    int m = mat[0].size();
    vector<vector<char>> res(m, vector<char>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            res[j][n-i-1] = mat[i][j];
    return res;
}

int main() {
    int n,m,x; cin>>n>>m>>x;
    vector<vector<char>> mat(n, vector<char>(m));
    
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> mat[i][j];

    for (int i = 0; i < x; i++)
        mat = rotate90(mat);

    for (const auto& row : mat) {
        for (char ch : row)
            cout << ch;
        cout << '\n';
    }
}