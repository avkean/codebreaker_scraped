#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main() {
	// your code goes here
    int n; cin >> n;
    vector<int> v1(n), v2(n); 
    for (int i = 0; i < n; i++) cin >> v1[i];
    for (int i = 0; i < n; i++) cin >> v2[i];
    sort(v1.begin(), v1.end());
    sort(v2.begin(), v2.end(), greater<int>());
    int ans = 0;
    for (int i = 0; i < n; i++) ans += v1[i]*v2[i];
    cout << ans;
    return 0;
}
