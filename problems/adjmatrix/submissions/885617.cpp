#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, e;
    cin >> n >> e;

    vector<vector<int>> adj(n, vector<int>(n, 0));

    for (int i = 0; i < e; i++) {
        int a, b;
        cin >> a >> b;
        a--; 
        b--;

        adj[a][b] = 1;
        adj[b][a] = 1;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << adj[i][j];
        }
        cout << "\n";
    }

    return 0;
}