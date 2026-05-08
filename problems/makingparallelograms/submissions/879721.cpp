#include <bits/stdc++.h>
using namespace std;
#define int long long
#define elif else if
#define inf (int) 1e7

signed main() {
	int n, index, pair=0;
    cin >> n;
    vector <int> Vec(inf);
    
    for (int i=0; i<inf; i++){
        Vec[i] = 0;
    }

    for (int i=0; i<n; i++){
        cin >> index;
        Vec[index-1]++;
    }

    for (int i=0; i<inf; i++){
        pair += Vec[i]/2;
    }

    cout << pair/2;
}
