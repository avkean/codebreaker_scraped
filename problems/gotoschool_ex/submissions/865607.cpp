#include <bits/stdc++.h>
using namespace std;
#define endl '\n'

signed main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0);
    int n,x; cin >> n;
    vector<int> dq(n,0);
    for (int i=0; i<n; i++){
        cin >> x;
        dq[x-1] = i+1;
    }
    for (int i=0; i<n; i++){
        cout << dq[i] << " ";
    }
}