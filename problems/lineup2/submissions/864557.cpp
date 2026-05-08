#include <bits/stdc++.h>
using namespace std;
#define int long long 
#define endl '\n'

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int n,q; cin >> n >> q;
    deque<int> dq;
    int t,x;
    for (int i=0; i<q; i++){
        cin >> t;
        if (t == 1){
            cin >> x;
            dq.push_back(x);
        }
        if (t == 2) dq.pop_back();
    }
    if (!dq.empty()){
        sort(dq.rbegin(), dq.rend());
        cout << dq[0];
    }
    else cout << 0;
}