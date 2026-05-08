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

    int n;
    cin >> n;

    vector<ll> dp(n+1, 0);
    dp[0] = 1;

    for (ll i = 1; i < n; i++) {
        for (ll j = n; j >= i; j--) {
            dp[j] += dp[j-i];
        }
    }

    // for (auto e: dp) {
    //     cout << e << ' ';
    // }
    // cout << '\n';

    cout << dp[n];
}
