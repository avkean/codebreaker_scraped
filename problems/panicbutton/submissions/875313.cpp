#include <bits/stdc++.h>
using namespace std;
#define int long long
#define elif else if

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
	int n, x, temp, count=0;
    cin >> n >> x;

    vector <pair <int, int>> Vec;
    vector <int> Alert(n);
    for (int i=0; i<n; i++){
        cin >> temp;
        Vec.push_back({temp, 0});
    }

    for (int i=0; i<n; i++){
        cin >> temp;
        Vec[i].second = temp;
    }

    for (int i=0; i<n; i++){
        if (Vec[i].first+x>=Vec[i].second){
            Alert[i] = 1;
        }
        else{
            Alert[i] = 0;
        }
    }

    // for (int i=0; i<n; i++){
    //    cout << Alert[i] << " ";
    // }
    // cout << "\n";

    for (int i=0; i<n; i++){
        if (Alert[i]>0){
            count++;

            if (i==n-1){
                for (int j=0; j<count; j++){
                   Alert[j + i-count+1] = count;
                }
            }
        }
        else {
            for (int j=0; j<count; j++){
                Alert[j + i-count] = count;
            }

            count = 0;
        }

        // cout << count << " ";
    }

    // cout << "\n";
    // for (int i=0; i<n; i++){
    //    cout << Alert[i] << " ";
    // }
    // cout << "\n";

    for (int i=0; i<n; i++){
        temp = 0;
        if (Alert[i]==0){
            temp++;
            if (i==0){
                temp += Alert[i+1];
            }
            elif (i==n-1){
                temp += Alert[i-1];
            }
            else {
                temp += Alert[i+1] + Alert[i-1];
            }

            cout << temp << " ";
        }
        else {
            cout << Alert[i] << " ";
        }
    }
}
