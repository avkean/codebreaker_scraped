#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ed "\n"
#define Nmax 100009
#define INF 100000000000000009
#define MOD 1000000007
#define rep(i,j,n) for(int i=(j);i<((int)n);i++)

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin >> n;
    vector<int> str(26, 0);
    
    rep(i, 0, n) {
        char a; cin >> a;
        int a_num = (int)(a - 'a');
        int index = 0;
        rep(j, 0, a_num) {
            index += str[j];
        }
        cout << index << ed;
        str[a_num]++;
    }
}