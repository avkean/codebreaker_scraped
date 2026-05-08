#include<bits/stdc++.h>
using namespace std;
const int SIZE = 1000;
int findMaxSquare(int material[SIZE][SIZE], int materialSize) {
    int n = materialSize;
    // preservo tu estructura: creo 'matriz' igual que en tu main original
    vector<vector<int>> matriz(n, vector<int> (n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            matriz[i][j] = material[i][j];

    // ahora hacemos la dp 
    vector<vector<int>> dp(n, vector<int> (n));
    // rellenamos la primer fila    
    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            if(matriz[i][j] == 0) continue;
            if(i == 0){
                dp[i][j] = 1;
                continue;
            }
            if(j == 0){
                dp[i][j] = 1;
                continue;
            }
            // me fijo si tengo un vecino malo
            if(matriz[i-1][j] == 0 || matriz[i][j-1] == 0 || matriz[i-1][j-1] == 0){
                dp[i][j] = 1;
                continue;
            }
            dp[i][j] = min(dp[i][j-1], min(dp[i-1][j], dp[i-1][j-1])) + 1;
            // luego vemos el anterior no ?
        }
    }
    // ahora nos fijemos el mayor 
    map<int, int> mapa;
    int mx = 0;
    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++) {
            mapa[dp[i][j]]++;
            mx=max(mx, dp[i][j]);
        }
        
    }
    return mx * mapa[mx];
}
