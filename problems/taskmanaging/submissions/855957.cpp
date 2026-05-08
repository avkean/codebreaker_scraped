#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main() {
	cin.tie(0);
    ios::sync_with_stdio(0);
    int n; cin >> n;
    deque <int> dq;
    for (int i = 0; i < n; i++){
        int x, y; cin >> x >> y;
        if (x == 1) dq.push_back(y);
        else dq[y-1] = 0;
    }
    bool gurt = 0;
    for (int i = dq.size() - 1; i >= 0; i--){
        if (dq[i] == 0) gurt = 1;
        if (gurt) dq[i] = 0;
    }
    for (auto i : dq) cout << i << " ";
    return 0;
}
