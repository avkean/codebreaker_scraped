#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(NULL);
    
    int h, w; cin >> h >> w;
    vector<vector<long long>>wall(h, vector<long long>(w));
    
    wall[0][0] = 1;
    char x;
    
    for (int i=0;i<h;i++) {
        for (int j=0;j<w;j++) {
            cin >> x;
            if (x == 'X') {
                wall[i][j] = 0;
                continue;
            }
            if (i > 0) {
                wall[i][j] = (wall[i][j] + wall[i-1][j])%1000000007;
            }
            if (j > 0) {
                wall[i][j] = (wall[i][j] + wall[i][j-1])%1000000007;
            }
            
        }
    }
    
    cout << wall[h-1][w-1];
}