#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main() {
    int n;
    cin >> n;
    int arr[n];
    for(int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    vector<int> ans;
    vector<int> num;

    for(int i = n-1; i >= 0; i--) {
        if((i+1)%2 == arr[i]%2) {
            ans.push_back(arr[i]);
            for(int j = 0; j < num.size(); j++) {
                ans.push_back(num[j]);
            }
            num.clear();
        }
        else {
            num.push_back(arr[i]);
        }
    }

    cout << ans.size() << '\n';
    for(int i = 0; i < ans.size(); i++) cout << ans[i] << ' ';
}