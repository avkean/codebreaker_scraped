#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    
    long long n, a, b;
    cin >> n >> a >> b;
    
    vector<pair<long long,int>> buildings(n);
    for (int i = 0; i < n; i++) {
        long long x, y;
        cin >> x >> y;
        buildings[i] = {abs(x - a) + abs(y - b), i + 1};
    }
    
    stable_sort(buildings.begin(), buildings.end());
    
    for (int i = 0; i < n; i++) {
        cout << buildings[i].second;
        if (i < n-1) cout << ' ';
    }
    cout << '\n';
    return 0;
}