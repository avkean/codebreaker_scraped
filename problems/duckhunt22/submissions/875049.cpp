#include <bits/stdc++.h>
using namespace std;
#define int long long
#define elif else if

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
	int n, temp, countneg=0, absolutesum=0;
    cin >> n;

    vector <int> Vec;
    for (int i=0; i<n; i++){
        cin >> temp;
        absolutesum += abs(temp);

        if (temp<0){
            countneg++;
        }

        Vec.push_back(abs(temp));
    }

    for (int i=0; i<n; i++){
        temp = Vec[i];

        if (temp==0){
            cout << absolutesum; return 0;
        }
    }

    if (countneg%2==0){
        cout << absolutesum;
    }
    else {
        cout << absolutesum - *min_element(Vec.begin(), Vec.end())*2;
    }
}
