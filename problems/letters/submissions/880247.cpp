#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    string line;
    getline(cin, line);
    
    // dp[i] = number of ways to have selected letters a..(a+i) so far
    vector<unsigned long long> dp(26, 0);
    
    for (char c : line) {
        if (!isalpha(c)) continue;
        int i = tolower(c) - 'a';
        if (i == 0)
            dp[0]++;
        else
            dp[i] += dp[i-1];
    }
    
    cout << dp[25] << "\n";
    return 0;
}