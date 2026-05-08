#include <bits/stdc++.h>
using namespace std;

int main(){
    long long n, m;
    cin >> n >> m;
    vector<int> x(n);
    vector<int> y(m);
    for (int i = 0; i < n; i++){
        for (int j = 0; j < m; j++){
            cin >> y[j];
        }
        sort(y.rbegin(), y.rend());
        x[i] = y[0];
    }
    sort(x.rbegin(), x.rend());
    cout << x[0];
    return 0;
}