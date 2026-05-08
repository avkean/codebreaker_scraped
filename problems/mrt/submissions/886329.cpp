#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int INF = 1023456789;
int mat[205][205];
signed main() {
	int n, e, q, temp1, temp2, cost, idk; cin >> n >> e >> q;
    for (int i = 0; i < 205; i++){
        for (int j = 0; j < 205; j++){
            mat[i][j] = INF;
        }
    }
    for (int i = 0; i < 205; i++){
        mat[i][i] = 0;
    }
    for (int i = 0; i < e; i++){
        cin >> temp1 >> temp2 >> cost;
        mat[temp1][temp2] = cost;
        mat[temp2][temp1] = cost;
    }
    for (int k = 0; k < n; k++){
        for (int i = 0; i < n; i++){
            for (int j = 0; j < n; j++){
                mat[i][j] = min(mat[i][j], mat[i][k] + mat[k][j]);
            }
        }
    }
    for (int i = 0; i < q; i++){
        cin >> temp1 >> temp2;
        int idk = mat[temp1][temp2];
        if (idk == INF) cout << -1 << "\n";
        else cout << idk << "\n";
    }
}
