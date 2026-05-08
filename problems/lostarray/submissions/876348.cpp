#include <bits/stdc++.h>
using namespace std;
#define int long long
#define elif else if
#define inf (int) 1e9

signed main() {
	int n, m, a, b, c;
    cin >> n >> m;

    vector <int> Vec(n);
    for (int i=0; i<n; i++){
        Vec[i] = 0;
    }

    for (int i=0; i<m; i++){
        cin >> a >> b >> c;
        a--; b--;
        if (c>Vec[a]){
            Vec[a] = c;
        }

        if (c>Vec[b]){
            Vec[b] = c;
        }
    }

    for (int i=0; i<n; i++){
        if (Vec[i] == 0){
            cout << inf << " ";
        }
        else {
            cout << Vec[i] << " ";
        }
    }
}
