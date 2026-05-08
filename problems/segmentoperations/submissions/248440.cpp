#include <bits/stdc++.h>
#define int long long
using namespace std;
// "Now make a promise, and treasure it preciously"  ~ Lee Saerom, Clover
// credits: syy
// Contribution to sum technique
// let S_i be the last segment that includes x. <-- line sweep
// S = ((a op b op c... op S_i-1) op2 S_i) op3 S_i+1 op4 S_i+2 ...
// if (a ... op S_i-1) doesn't contain x, op2 till end not intersect.
// number of ways = ways to form set without x * (2^(N-i+1))
// if (a ... op S_i-1) contain x, op2 not diff, op3 till end not intersect
// number of ways = ways to form set with x * 2 * (2^(N-i))
//                = ways to form set with x * (2^(N-i+1))
// total number of ways = ways to form set with and without x * (2^(N-i))
//                      = 3^(i-2) * 2^(N-i+1)
const int mod = 998244353;
int pow2[300003], pow3[300003];
vector<int> st[300003], en[300003];
main(){
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n; cin >> n;
    int maxi = 0;
    pow2[0] = pow3[0] = 1;
    for (int i = 1; i <= n; i++){
        int l, r; cin >> l >> r;
        st[l].push_back(i);
        en[r+1].push_back(i);
        maxi = max(maxi, r);
        pow2[i] = pow2[i-1] * 2; pow2[i] %= mod;
        pow3[i] = pow3[i-1] * 3; pow3[i] %= mod;
    }
    int ans = 0;
    set<int> inds;
    for (int x = 0; x <= maxi+2; x++){
        for (auto i : en[x]) inds.erase(i);
        for (auto i : st[x]) inds.insert(i);
        if (inds.empty()) continue;
        int i = *inds.rbegin();
        ans += (pow3[max(0ll,i-2)] * pow2[min(n-1,n-i+1)]) % mod;
        ans %= mod;
    }
    cout << ans << '\n';
}