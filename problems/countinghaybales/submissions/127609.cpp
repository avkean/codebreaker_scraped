#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
using namespace std;
int block[2][5001];
int arr[5001];
int pos[5001];
int dp[5001][5001];
const int mod = 1e9+7;
main(){
    ios_base::sync_with_stdio(0); cin.tie(0);
    int T; cin >> T;
    while (T--){
        int n; cin >> n;
        int odd = 0, even = 0;
        for (int i = 0; i < n; i++){
            int x; cin >> x;
            if (x % 2 == 0){
                even++;
                pos[i] = even;
            } else {
                odd++;
                pos[i] = odd;
            }
            arr[i] = x;
        }
        memset(block, 0, sizeof block);
        for (int i = 0; i < n; i++){
            for (int j = i+1; j < n; j++){
                if (arr[i] % 2 == arr[j] % 2 || abs(arr[i] - arr[j]) <= 1) continue;
                block[arr[j]%2][pos[j]] = pos[i];
            }
        }
        memset(dp, 0, sizeof dp);
        dp[0][0] = 1;
        for (int i = 0; i <= even; i++){
            for (int j = 0; j <= odd; j++){
                if (i > 0 && block[0][i] <= j) dp[i][j] += dp[i-1][j];
                if (j > 0 && block[1][j] <= i) dp[i][j] += dp[i][j-1];
                dp[i][j] %= mod;
            }
        }
        cout << dp[even][odd] << endl;
    }
}