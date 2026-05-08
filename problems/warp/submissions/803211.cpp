#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int n; cin >> n;
    string b[n];
    for (int i = 0; i < n; i++) {
        int s; cin >> s;
        //now we need to convert it to binary :)
        string bin = "";
        for (int x = 30; x >= 0; x--) {
            if (s >= pow(2, x)) bin = bin+"1";
            else bin = bin+"0";
            s = s%(int)(pow(2, x));
        } b[i] = bin;
    }
    long long count[31], dp[n]; for (int i = 0; i < 31; i++) count[i] = 0;
    dp[0] = 1; for (int i = 1; i < n; i++) dp[i] = 0;
    for (int i = 0; i < 31; i++) {
        if (b[0][i] == '1') count[i] = count[i]+1;
    }
    for (int i = 1; i < n; i++) {
        for (int j = 0; j < 31; j++) {
            if (b[i][j] == '1') dp[i] = (dp[i]+count[j])%1000000007;
        }
        for (int j = 0; j < 31; j++) {
            if (b[i][j] == '1') count[j] = (count[j]+dp[i])%1000000007;
        }
    } cout << dp[n-1];
}