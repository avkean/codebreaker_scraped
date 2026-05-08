#include <iostream> 
#include <algorithm>
#include <vector>

using namespace std;
int N;
vector<vector<int>> costs;
vector<vector<int>> dp;
const int INF = 1e8;
int main() {
    cin >> N;
    costs.resize(3, vector<int>(N, 0));
    dp.resize(N, vector<int>(3, 0));

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < N; j++) {
            cin >> costs[i][j];
        }
    }

    dp[0][0] = costs[0][0];
    dp[0][1] = INF;
    dp[0][2] = INF;

    for (int i = 1; i < N; i++) {
        for (int p = 0; p < 3; p++) {
            dp[i][p] = min(dp[i - 1][p], dp[i - 1][max(p - 1, 0)]) + costs[p][i];
        }
    }
    cout << dp[N - 1][2] << "\n";
}