#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

vector<int> num;
ll dp[20][11][11][2][2]; // idx, last1, last2, tight, hasStarted

// top-down digit DP
ll derp(int pos, int last1, int last2, bool tight, bool hasStarted) {
    if(pos == num.size()) return 1; // zero is valid by default

    if(dp[pos][last1][last2][tight][hasStarted] != -1)
        return dp[pos][last1][last2][tight][hasStarted];

    ll res = 0;
    int limit = tight ? num[pos] : 9;

    for(int d = 0; d <= limit; d++) {
        bool newHasStarted = hasStarted || (d != 0);
        bool newTight = tight && (d == limit);

        // skip palindromes only if the number has started
        if(newHasStarted) {
            if(d == last1) continue; // palindrome length 2
            if(d == last2) continue; // palindrome length 3
        }

        int newLast1 = newHasStarted ? d : 10;
        int newLast2 = hasStarted ? last1 : 10;

        res += derp(pos+1, newLast1, newLast2, newTight, newHasStarted);
    }

    return dp[pos][last1][last2][tight][hasStarted] = res;
}

// convert number to digit array
void dcmp(ll x){
    num.clear();
    if(x == 0) num.push_back(0);
    while(x > 0) {
        num.push_back(x % 10);
        x /= 10;
    }
    reverse(num.begin(), num.end());
}

// solve: number of palindrome-free numbers <= x
ll solve(ll x){
    dcmp(x);
    memset(dp, -1, sizeof(dp)); // use -1 to mark unvisited
    return derp(0, 10, 10, true, false);
}

int main() {
    ll a, b;
    cin >> a >> b;

    ll res = solve(b) - (a > 0 ? solve(a-1) : 0);
    cout << res << "\n";
}
