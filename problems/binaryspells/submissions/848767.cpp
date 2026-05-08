#include <bits/stdc++.h>
using namespace std;
#define int long long
#define elif else if

signed main() {
    cin.tie(0); ios_base::sync_with_stdio(0);
	int n, x, j=0, sum=0;
    double index=0, a, b, c;
    cin >> n >> x;
    vector <vector <double>> vecVec;
    for (int i=0; i<n; i++){
        cin >> a; b = pow(2, index); c = a;
        vecVec.push_back({c/b, a, b});
        // cout << vecVec[i][0] << " ";
        index++;
    }

    sort(vecVec.begin(), vecVec.end(), greater());
    // cout << "\n";

    // for (int i=0; i<n; i++){
    //     cout << vecVec[i][0] << " ";
    // }

    while (j<n){
        int temp = vecVec[j][2], temp1 = vecVec[j][1];
        if (x>=temp){
            sum += temp1 * (x/temp);
            x -= temp * (x/temp);
        }
        else {
            j++;
        }
    }

    cout << sum;
}
