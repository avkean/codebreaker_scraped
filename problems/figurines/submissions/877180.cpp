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


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> A(n);
    for (int i = 0; i < n; i++) {
        cin >> A[i];
    }

    vector<int> dp (m+1, 0);
    dp[0] = 1;

    for (int i = 0; i < n; i++) {
        for (int j = m; j >= A[i]; j--) {
            dp[j] = (dp[j] + dp[j-A[i]]) % MOD;
        }
    }

    cout << dp[m];

}
