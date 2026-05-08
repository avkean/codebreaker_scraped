#include <iostream>
#include <vector>
#include <algorithm>
#define int long long
using namespace std;

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int r, c;
    cin >> r >> c;

    vector<vector<int>> art(r, vector<int>(c));
    for(int i = 0; i < r; i++){
        for(int j = 0; j < c; j++){
            cin >> art[i][j];
        }
    }

    static int up[1005];

    int ans = 0;

    for(int i = 0; i < r; i++){
        for(int j = 0; j < c; j++){
            up[j] = max(art[i][j], up[j] + art[i][j]);
        }

        int cur = 0;
        for(int j = 0; j < c; j++){
            cur = max(up[j], cur + up[j]);
            ans = max(ans, cur);
        }
    }

    cout << ans << '\n';
}
