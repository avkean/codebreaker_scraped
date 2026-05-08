#include <bits/stdc++.h>
#define show(x,y) cout << y << " " << #x << endl;
using namespace std;
string n;
long long memo[5000][5000];
int lps(long long p, long long q) {
    if (q < p) { 
        return 0;
    }
    if (memo[p][q] != -1) {
        return memo[p][q];
    }
    if (n[p] == n[q]) {
        if (p<q)memo[p][q] = max(2+lps(p+1,q-1), max(lps(p, q-1), lps(p+1, q)));
        else memo[p][q] = max(1+lps(p+1,q-1), max(lps(p, q-1), lps(p+1, q)));
        return memo[p][q];
    } 
    memo[p][q] = max(lps(p, q-1), lps(p+1, q));
    return memo[p][q];
}
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> n;
    for (long long x=0;x<n.length();x++) {
        for (long long y=0; y<n.length();y++) {
            memo[x][y] = -1;
        }
    }
    long long ans = lps(0, n.length() - 1);
    cout << ans;
}