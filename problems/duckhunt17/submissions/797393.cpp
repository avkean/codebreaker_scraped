#include <bits/stdc++.h>
using namespace std;
#define int long long 
#define endl '\n'

signed main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	int n,m,q,t,a,b; cin >> n >> m >> q;
    deque<set<int>> dq(n);
    for (int i=0; i<q; i++){
        cin >> t >> a;
        a--;
        if (t==1){
            cin >> b;
            dq[a].insert(b);
        }
        else if (t==2) {
            dq[a].insert(0);
        }
        else {
            if (dq[a].find(0) != dq[a].end()){
                cout << m << endl;
            }
            else cout << (int)dq[a].size() << endl;
        }
    }
}