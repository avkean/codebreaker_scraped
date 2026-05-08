#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'

signed main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	int n,k; cin >> n >> k;
    if (k>1){
        cout << "YES";
        return 0;
    }
    int a[n];
    for (int i=0; i<n; i++){
        cin >> a[i];
    }
    int min=a[0];
    for (int i=1; i<n; i++){
        if (a[i]>=min) min=a[i];
        else {
            cout << "NO";
            return 0;
        }
    }
    cout << "YES";
}