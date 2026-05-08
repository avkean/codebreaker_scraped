#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define endl '\n'
#define endll cout << '\n'
#define sp ' '
#define pii pair<int,int>

int32_t main() {ios_base::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
    int t;
    cin >> t;
    while (t--){
        int x1,y1,x2,y2;
    cin >> x1 >> y1 >> x2 >> y2;
    int dx = abs(x1-x2), dy = abs(y1-y2);
    if(dx == 0 || dy == 0) cout << dx+dy;
    else cout << dx+dy+2;
    endll;
    }
}