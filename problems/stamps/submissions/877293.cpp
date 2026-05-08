#include <iostream>
#include <cmath>
#include <algorithm>
#include <iterator>
#include <stack>
#include <queue>
#include <deque>
#include <cassert>
#include <bitset>
#include <numeric>
#include <set>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <string>
#include <list>
#include <cstring>
#include <utility>
#include <climits>


using namespace std;
using ll = long long;
ll MOD = 998244353;
pair<ll,ll> dp [105][10005];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int p, s;
    cin >> p >> s;

    vector<int> v (s+1);
    for (int i = 1; i <= s; i++) {
        cin >> v [i];
    }


    for (int i = 0; i <= s; i++) {
        for (int j = 0; j <= p; j++) {
            dp[i][j] = {1e18,1e18};
        }
    }

    dp[0][0] = {0,1};

    for (int i = 1; i <= s; i++) {
        for (int j = 0; j <= p; j++) {
            //Same A increase ways
            if (dp[i-1][j].first == dp[i][j].first) {
                dp[i][j].second += dp[i-1][j].second;
            }
            else {
            //Better A copy
                if (dp[i-1][j].first < dp[i][j].first) {
                    dp[i][j].first = dp[i-1][j].first;
                    dp[i][j].second = dp[i-1][j].second;
                }
            }
            //still hv budget
            if (j - v[i] >= 0) {
                //Same A increase ways
                if (dp[i][j - v[i]].first + 1 == dp[i][j].first) {
                    dp[i][j].second += dp[i][j - v[i]].second;
                }
                else {
                    // Better A copy
                    if (dp[i][j -v[i]].first + 1 < dp[i][j].first) {
                        dp[i][j].first = dp[i][j - v[i]].first + 1;
                        dp[i][j].second = dp[i][j - v[i]].second;
                    }
                }
            }

        }

    }

    if (dp[s][p].first == 1e18 || dp[s][p].second == 1e18) {
        cout << -1;
    }
    else {
        cout << dp[s][p].first << '\n';
        cout << dp[s][p].second;
    }
}
