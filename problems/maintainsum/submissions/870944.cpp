#include <bits/stdc++.h>
using namespace std;
#define int long long
#define elif else if

signed main() {
	int n, q, index, temp, sum=0;
    cin >> n >> q;
    vector <int> Vec(n);

    for (int i=0; i<q; i++){
        cin >> index >> temp;

        sum += temp - Vec[index-1];
        Vec[index-1] = temp;
        cout << sum << "\n";
    }
}
