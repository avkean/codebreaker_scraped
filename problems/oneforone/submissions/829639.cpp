#include <bits/stdc++.h>
#define int long long
using namespace std;
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int n, minCost = 0, maxCost = 0;
    cin >> n;
    deque<int> a;
    for(int i = 0; i < n; i++){
        int x;
        cin >> x;
        a.push_back(x);
    }
    sort(a.begin(), a.end(), greater<int>());
    for(int i = 0; i < n; i += 2) minCost += a[i];
    int l = 0, r = n-1;
    while(l <= r){
        maxCost += a[l];
        l++;
        r--;
    }
    cout << minCost << " " << maxCost;
}
