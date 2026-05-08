#include <bits/stdc++.h>
#define show(x,y) cout << y << " " << #x << endl;
using namespace std;
string n, m;
long long memo[1000][1000];
int lcs(long long p, long long q) {
    if (p == n.length() or q == m.length()) {
        return 0;
    } if (memo[p][q] != -1) {
        return memo[p][q];
    }
    if (n[p] == m[q]) {
        memo[p][q] = max(1 + lcs(p+1, q + 1), max(lcs(p+1, q), lcs(p, q +1)));
        return memo[p][q];
    } 
    memo[p][q] = max(lcs(p, q+1), lcs(p+1, q));
    return memo[p][q];
}
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> n >> m;
    for (long long x=0;x<n.length();x++) {
        for (long long y=0; y<m.length();y++) {
            memo[x][y] = -1;
        }
    }
    cout << lcs(0, 0);
}