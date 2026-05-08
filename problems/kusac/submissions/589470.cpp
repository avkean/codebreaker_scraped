#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main() {
    int N, M;
    cin >> N >> M;
    int gcd_nm = gcd(N, M);
    cout << (M - gcd_nm) << endl;
    return 0;
}
