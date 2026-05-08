#include <bits/stdc++.h>
using namespace std;
#define int long long
#define elif else if
#define inf (int) 1e9

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

	int n, m, k, x, y, temp;
    cin >> n >> m >> k;

    int count = n*m, xamount=0, yamount=0;
    vector <int> X, Y;

    for (int i=0; i<k; i++){
        cin >> x >> y;
        X.push_back(x); Y.push_back(y);
    }

    sort(X.begin(), X.end());
    sort(Y.begin(), Y.end());

    temp = 0;
    for (int i=0; i<X.size(); i++){
        if (temp!=X[i]){
            temp = X[i];
        xamount++;
        }
    }

    temp = 0;
    for (int i=0; i<Y.size(); i++){
        if (temp!=Y[i]){
            temp = Y[i];
        yamount++;
        }
    }

    cout << count - (xamount*m + yamount*(n-xamount));
}
