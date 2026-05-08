#include <bits/stdc++.h>
using namespace std;
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    long long h, w, k, i, j, sum, subtraction;
    cin >> h >> w >> k;
    long long arrh[h][w];
    sum = 0;
    for (i=0; i<h; i++) {
        for (j=0; j<w; j++) {
            cin >> arrh[i][j];
            sum += arrh[i][j];
        }
    }
    subtraction = k*((w-1)*h+(h-1)*w);
    cout << sum-subtraction;
    return 0;
}