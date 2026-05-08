#include <bits/stdc++.h>
using namespace std;
#define int long long
#define elif else if
#define inf (int) 1e10

signed main() {
	int n, min=inf, count=0;
    cin >> n;
    vector <int> Vec(n);

    for (int i=0; i<n; i++){
        cin >> Vec[i];
        if (Vec[i]<min){
            min = Vec[i];
            count++;
        }
    }

    cout << count;
}
