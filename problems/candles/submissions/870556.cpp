#include <bits/stdc++.h>
using namespace std;
#define int long long
#define elif else if

signed main() {
	int n, k, temp, sum=0, tempsum=0;
    cin >> n >> k;

    vector <int> Vec(n), Sum;
    for (int i=0; i<n; i++){
        cin >> Vec[i];
    }

    for (int i=0; i<n-(k-1); i++){
        sum = abs(Vec[i]) + abs(Vec[i+(k-1)] - Vec[i]);
        tempsum = abs(Vec[i+(k-1)]) + abs(Vec[i+(k-1)] - Vec[i]);
        
        if (sum<tempsum){
            Sum.push_back(sum);
        }
        else {
            Sum.push_back(tempsum);
        }
    }

    cout << *min_element(Sum.begin(), Sum.end());
}
