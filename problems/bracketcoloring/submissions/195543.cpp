#include <bits/stdc++.h>
using namespace std;
#define pii pair<int, int>
#define int long long
// I’ve waited for tomorrow, the pounding heartbeat ~ Im Yeojin, Flip That
int matches[703];
int memo[703][703][3][3]; // 0 - not coloured, 1 - coloured blue, 2 - coloured red
const int mod = 1000000007;
int dp(int l, int r, int lftc, int rgtc){
    if (l > r) return 1;
    if (memo[l][r][lftc][rgtc] != -1) return memo[l][r][lftc][rgtc];
    int ans = 0;
    for (int i = 0; i < 3; i++){
        for (int j = 0; j < 3; j++){
            if (i==j) continue;
            if (!(i==0 || j==0)) continue;
            if (lftc > 0 && lftc == i) continue;
            if (rgtc > 0 && r == matches[l] && rgtc == j) continue;
            ans += dp(l+1, matches[l]-1, i, j) * dp(matches[l]+1, r, j, rgtc);
            ans %= mod;
        }
    }
    return memo[l][r][lftc][rgtc] = ans;
}
int32_t main(){
    string s; cin >> s;
    stack<int> opens;
    for (int i = 0; i < s.length(); i++){
        if (s[i] == '(') opens.push(i);
        else {
            matches[opens.top()] = i;
            opens.pop();
        }
    }
    memset(memo, -1, sizeof memo);
    cout << dp(0, s.length()-1, 0, 0);
}