#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n);
    vector<int> b(n);
    for (int i = 0; i < n; i++){
      cin >> a[i];
    }
    for (int i = 0; i < n; i++){
      cin >> b[i];
    }
    vector<int> need(n);
    for (int i = 0; i < n; i++) {
        need[i] = (100000 + a[i] + 1) / 2; 
    }

    sort(need.begin(), need.end());
    sort(b.begin(), b.end());

    int i = 0;
    int j = 0;
    int ans = 0;
    while (i < n && j < n) {
        if (b[j] >= need[i]) {
            ans++;
            i++;
            j++;
        } 
        else {
            j++;
        }
    }

    cout << ans;
    return 0;
}